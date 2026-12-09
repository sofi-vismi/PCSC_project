// Extra MathJax setup for Doxygen (see MATHJAX_CODEFILE in Doxyfile).
// Enables inline formulas written as $...$, as on GitHub.
MathJax.Hub.Config({
  tex2jax: {
    inlineMath: [['$', '$'], ['\\(', '\\)']],
    processEscapes: true
  }
});
