TARGETS = dotenv.o

all: $(TARGETS)
	ar rcs libdotenv.a dotenv.o

clean:
	rm -f *.o *.a

dotenv.o: dotenv.c dotenv.h
