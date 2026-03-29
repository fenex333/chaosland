TARGETS = monocypher.o

all: $(TARGETS)
	ar rcs libmonocypher.a monocypher.o

clean:
	rm -f *.o *.a

monocypher.o: monocypher.c monocypher.h
