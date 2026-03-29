TARGETS = glicko.o

all: $(TARGETS)
	ar rcs libglicko2.a glicko.o

clean:
	rm -f *.o *.a

glicko.o: glicko.cpp glicko.hpp config.hpp
