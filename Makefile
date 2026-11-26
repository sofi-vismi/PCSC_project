
CXXFLAGS=-g -Wall
CC_FILES     = function.cc domain.cc grid.cc solver.cc midpoint.cc cavalieri.cc trapezoid.cc
OBJ_FILES    = function.o domain.o grid.o solver.o midpoint.o cavalieri.o trapezoid.o
HEADER_FILES = function.hh domain.hh grid.hh solver.hh midpoint.hh cavalieri.hh trapezoid.hh

EXEC=main

$(EXEC): $(OBJ_FILES) main.o
	g++ -g $(OBJ_FILES) main.o -o $@

.o: $(HEADER_FILES)
	g++ -c $(CXXFLAGS) $^ -o $@

clean:
	rm -f *.o *~ $(EXEC)

