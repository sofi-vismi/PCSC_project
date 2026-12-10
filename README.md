# Numerical Integration on General Domains

A C++20 program that computes

$$I = \int_{T(\Omega)} f(\mathbf{y})\, d\mathbf{y} = \int_{\Omega} f(T(\mathbf{x}))\, |\det J_T(\mathbf{x})|\, d\mathbf{x}$$

where the domain $\Omega \subset \mathbb{R}^{DIM}$ is given as a set of inequalities,
$T$ is an optional mapping with Jacobian determinant $\det J_T$, and $f$ is a formula.

The domain is covered by a uniform grid on its bounding box; the elements cut by the
boundary are refined by recursive bisection. On each element a tensor product of a
one-dimensional rule (Midpoint, Trapezoid or Cavalieri-Simpson) is applied.

Authors: Daniel Kreif, Sofia Vismara.

---

## 1. How to compile

Requirements: CMake ≥ 3.14, a C++20 compiler (GCC or Clang), and an internet connection
for the first configuration ([argparse](https://github.com/p-ranav/argparse) v3.1 and
[GoogleTest](https://github.com/google/googletest) v1.15.2 are downloaded with
`FetchContent`). The expression parser [tinyexpr](https://github.com/codeplea/tinyexpr)
is shipped in `src/parser/`.

```bash
cmake -S . -B build
cmake --build build
```

This produces the program `build/integrate` and the test executable
`build/tests/unit_tests`. Add `-DBUILD_TESTING=OFF` to skip the tests.

Documentation: `doxygen Doxyfile`, then open `docs/html/index.html`.

## 2. Usage

Parameters are given on the command line, in a config file (`-c`), or both.
A key may appear in only one of the two.

| Option | File key | Meaning | Default |
|---|---|---|---|
| `-c, --config` | | Config file, one `key = value` per line, `#` for comments | |
| `-n, --dim` | `dim` | Dimension of the problem: 1, 2 or 3 | `2` |
| `-f, --function` | `function` | Integrand $f$ | required |
| `-d, --domain` | `domain` | Inequalities separated by commas | required |
| `-b, --box` | `box` | Bounding box `xmin xmax ymin ymax` | required |
| `-g, --cells` | `cells` | Grid cells: one number, or one per direction | `1` |
| `-t, --mapping` | `mapping` | Components of $T$, separated by commas | identity |
| `-j, --jacobian` | `jacobian` | $\det J_T$ | `1` |
| `-m, --method` | `method` | `Midpoint`, `Trapezoid` or `Cavalieri` | `Midpoint` |
| `-r, --depth` | `depth` | Maximum refinement depth (0 to 20) | `5` |
| `-o, --output` | `output` | `CLI` or `File` | `CLI` |
| `--output-file` | `output_file` | Output file, required with `File` | |

`-h` prints the help, `-v` the version. Method and output names ignore case.
Formulas use `x, y, z` as variables and the tinyexpr syntax: write `2*x`, not `2x`.

**Example 1, command line.** Integral of $xy$ on the unit square (exact value 0.25):

```bash
./build/integrate -f "x*y" -d "0 <= x <= 1, 0 <= y <= 1" -b "0 1 0 1" -m Cavalieri
```

```bash
Function : x*y
Domain   : 0 <= x <= 1, 0 <= y <= 1
Mapping  : x, y
Depth    : 5
Integral = 0.25
```

**Example 2, config file with a mapping.** Area of the unit disk in polar
coordinates, $T(r,\theta) = (r\cos\theta,\ r\sin\theta)$, $\det J_T = r$ (exact value $\pi$):

```ini
# examples/polar.cfg
function = 1
domain   = 0 <= x <= 1, 0 <= y <= 2*pi
box      = 0 1 0 6.2832
cells    = 8
depth    = 0
mapping  = x*cos(y), x*sin(y)
jacobian = x
method   = Cavalieri
```

```bash
./build/integrate -c examples/polar.cfg
```

```bash
Function : 1
Domain   : 0 <= x <= 1, 0 <= y <= 2*pi
Mapping  : x*cos(y), x*sin(y)
Depth    : 0
Integral = 3.14159
```

## 3. Program flow

`main.cpp` runs five steps:

1. **Read.** `ConfigReader::read` merges the command line and the config file, checks
   every value and returns a `Config`. "Invalid input throws a subclass of IntegrationError 
   (ConfigError, ParseError, DomainError, SolverError, OutputError); main prints its 
   message and returns 1. Any other exception is a bug and returns 2."
2. **Parse.** `Function`, `Domain` and `Mapping` are built from the strings of the
   `Config` through `ExpressionParser`. `Domain` splits the box into a uniform grid.
3. **Quadrature rule.** `createAxis` builds one `QuadAxis` per direction;
   `QuadMethod` takes their tensor product on the reference element $[-1,1]^{DIM}$.
4. **Assemble and solve.** `Geometry` keeps the grid elements inside the domain and
   refines the boundary ones. `Problem` maps the reference quadrature points onto each
   element and then through $T$. `Solver` returns $\sum_k w_k\, f(\mathbf{y}_k)$.
5. **Write.** `createOutputWriter` returns a `CliWriter` or a `FileWriter`, which
   writes the result.

```
Config ─► Function, Domain, Mapping ─► Geometry ─► Problem ◄─ QuadMethod ◄─ QuadAxis ×DIM
                                                      │
                                                   Solver ─► OutputWriter
```

## 4. Code structure

All classes are header-only and templated on the dimension `DIM` where it matters.
The full interface is in the Doxygen documentation.

| Folder | Classes | Role |
|---|---|---|
| `config/` | `Config`, `ConfigReader`, `ConfigError` | Parameters of one run, read and checked |
| `parser/` | `ExpressionParser`, `Expression`, `Constraint`, splitting helpers, `ParseError` | Text → callable functions and inequality systems |
| `domains/` | `Point`, `EvalPoint`, `Element`, `Domain` | Geometry: points, hyper-rectangles, domain |
| `functions/` | `Function`, `Mapping` | Integrand, change of variables and Jacobian |
| `quad/` | `QuadAxis` ◄ `Midpoint`, `Trapezoid`, `Cavalieri`; `createAxis` | 1D rules on $[-1,1]$ |
| `solving/` | `QuadMethod`, `Geometry`, `Problem`, `Solver` | Tensor product, refinement, assembly, sum |
| `output/` | `OutputWriter` ◄ `CliWriter`, `FileWriter`; `createOutputWriter` | Where the result goes |
| `errors/` | `IntegrationError` | Base class of all errors caused by the user's input |
Design choices:

- **Run-time polymorphism only where the choice is made at run time.** The rule and the
  output are chosen by the user, so `QuadAxis` and `OutputWriter` are abstract classes
  created by a factory and owned through `std::unique_ptr`.
- **Templates where the choice is known at compile time.** The dimension fixes the size
  of `Point` (`std::array<double, DIM>`) and the $2^{DIM}$ vertices of an `Element`.
- **Composition over inheritance.** `EvalPoint` holds a `Point` and a weight: a weighted
  point is not a special kind of point.
- **One executable.** The behaviour changes through the readers, without recompiling.

![Class diagram](images/class_hierarchy.png){html: width=95%}

### Ownership and lifetimes

Large objects are not copied: several classes keep a non-owning reference to an
object built before them.

| Class | Refers to | Stored as |
|---|---|---|
| `Geometry` | `Domain` | `const Domain<DIM>&` |
| `Problem` | `Geometry` | `const Geometry<DIM>&` |
| `Solver` | `Function`, `Problem` | `const Function<DIM>&`, `const Problem<DIM>&` |
| `QuadMethod` | the `DIM` `QuadAxis` objects | `std::reference_wrapper<const QuadAxis>` |

The `QuadAxis` objects are owned by `std::unique_ptr`s in `main`. `Problem` keeps
copies of the small objects, `QuadMethod` and `Mapping`.

Each referenced object must outlive the object that refers to it. 

### Naming conventions

We follow Pitt-Francis & Whiteley (sec. 6.6): classes in `PascalCase`, local variables
in `snake_case`, private and protected members prefixed with `m` (`mDomain`), pointers
with `p`. Methods are in `lowerCamelCase` and start with a verb (`getMin`,
`subdivideElement`).

## 5. Tests

```bash
ctest --test-dir build          # or ./build/tests/unit_tests
```

GoogleTest, one executable, 15 files:

| Area | What is checked |
|---|---|
| `Point` | `+`, `-`, scalar `*` and `/` in 1D and 3D; `a*p == p*a` |
| `Element` | min/max corners, subdivision into $2^{DIM}$ half-sized children, wrong vertex count |
| 1D rules | weights sum to the interval length; Midpoint exact on linear functions; Trapezoid not exact on $x^2$; Cavalieri exact on cubics, not on quartics |
| `QuadMethod` | $N^{DIM}$ points and weights summing to $2^{DIM}$ in 1D, 2D, 3D; Cavalieri exact on $x^2y^2$ |
| Parser | formula evaluation, operator precedence, constants, invalid input, chained and strict/non-strict inequalities |
| `Domain`, `Geometry` | grid on the box, membership, invalid box, depth too large |
| `Function`, `Mapping` | evaluation, identity mapping, wrong number of components |
| `Solver` | $\int_{[0,1]^2} xy = 0.25$ (to $10^{-10}$); area of the unit disk in polar coordinates $= \pi$ (to $10^{-3}$) |
| `ConfigReader` | file and command line, defaults, comments, repeated or unknown keys, invalid values |
| `OutputWriter` | CLI and file writers, bad path, factory |

**Convergence** (`tests/test_convergence.cpp`):

| Case | Error | Observed order |
|---|---|---|
| Midpoint, $\int_0^1 x^2$, 4 → 16 cells | 5.2e-3 → 3.3e-4 | 2 (ratio 16) |
| Unit disk, 8×8 cells, depth 2/4/6/8 | 6.2e-2, 2.1e-2, 6.1e-3, 1.5e-3 | 1 in $h$ (÷4 every 2 levels) |
| Triangle, depth 2/4/6/8 | 3.1e-2, 7.8e-3, 2.0e-3, 4.9e-4 | 1 in $h$ |

Inside the domain the rule keeps its order; the curved or slanted boundary limits the
total error to first order.

## 6. Limitations and known problems

- **First-order error at curved boundaries.** At maximum depth a boundary element is
  kept whole if at least half of its vertices are inside, and dropped otherwise. This is a heuristic choice, not one dictated by theoretical results.
- **Small features can be lost.** An element with no vertex inside is dropped without
  refinement, so parts of the domain smaller than a grid cell may be missed. Use more
  `cells` to refine the initial grid more.
- **Cost.** Each level can multiply the boundary elements by $2^{DIM}$; the depth is
  limited to 20.
- **No check on the mapping.** The program does not check that `jacobian` is the
  determinant of the Jacobian of `mapping`, nor that $T$ is injective. This checkes are left to the user.
- **Negative values on the command line.** argparse reads a value starting with `-` as
  an option, so `-b -1 1 -1 1` fails. Use a leading space (`-b " -1 1 -1 1"`) or a
  config file.

## 7. Possible extensions

- **Different rules per axis.** `QuadMethod` takes the tensor product of `DIM`
  independent `QuadAxis` objects, so a different rule on each axis already works in
  the code. Only the user interface (config key and command line option) is missing.
- **New 1D rules.** A new rule, e.g. Gauss-Legendre, only needs a new subclass of
  `QuadAxis` that fills its points and weights on [-1, 1], plus one case in
  `createAxis`. No other class changes.
- **Other dimensions.** The classes are templated on `DIM`, but `main` only instantiates
  `run<1>`, `run<2>` and `run<3>`, and the parser knows the variables `x, y, z`. A
  higher dimension needs more variable names in the parser and one more `case` in the
  switch. Note that an element has 2^DIM vertices, so the cost grows quickly.
- **Other integrands.** `Function` stores a `std::function<double(const Point&)>`:
  the solver only needs to evaluate f at a point. An integrand given by data, e.g.
  an interpolation of measured values, only needs a new way to build that callable.
- **Other domains.** `Domain` only provides the starting grid on the bounding box and
  the test "is this point inside?", stored as a `std::function<bool(const Point&)>`.
  Any inside-test fits, e.g. a level set or a point-in-polygon test on a closed
  boundary mesh.
- **Vector-valued integrands.** Solver::solve only sums f(x) * w. Templating Function 
  and Solver on the return type would give vector-valued integrals without changing Domain, 
  Geometry, QuadMethod or Problem. Current implementetion requires the integral of each 
  components of the function to be calculated on its own.

## 8. Use of AI assistance

During the project we used LLM assistants, ChatGPT (OpenAI) and Claude (Anthropic),
as tools under our control and aligned with the goals of the course.

| Part | How the LLMs were used |
|---|---|
| `README.md` | First draft generated from our code, then edited by us |
| `tests/` | Suggested test cases; some code was generated, then reviewed and adapted by us |
| Code design and architecture | Discussed our proposal of class structures, interfaces and design choices; suggestions were critically evaluated by us |
| Implementation support | Assisted with individual C++ implementations and code modifications, which were reviewed and integrated by us |
| Small code changes | Renaming, uniform conventions |
| Doxygen documentation | Formatted our comments |

More generally, we used LLMs as supplementary tools throughout development to discuss implementation choices, clarify numerical and programming concepts, identify potential bugs, check naming consistency, find typos and improve code readability. All generated suggestions and code were reviewed, tested and adapted by us, and the final implementation and design decisions remained our responsibility.