TARGETS = pcg.o

all: $(TARGETS)
	ar rcs libpcg.a pcg.o

clean:
	rm -f *.o *.a

pcg.o: pcg.c pcg.h
