CXX = g++ -std=c++11 -pedantic -s -O3 -Wall -Wextra -fno-rtti -fno-exceptions -fmax-errors=1
LIB = -lmonocypher -lglicko2 -ldotenv -lpcg -static-libgcc -static-libstdc++
INC = -Ilib -Iassets -Ilib/monocypher -Ilib/glicko2 -Ilib/dotenv -Ilib/pcg -Ilib/raylib/src
LNK = -Llib/monocypher -Llib/glicko2 -Llib/dotenv -Llib/pcg -Llib/raylib/src

TARGETS-S = src/api.o src/card.o src/game.o src/server.o src/protocol.o
TARGETS-C = src/client.o src/textgen.o src/spritegen.o src/assets.o src/protocol.o

all: server client

deps:
	$(MAKE) -C lib/pcg
	$(MAKE) -C lib/dotenv
	$(MAKE) -C lib/glicko2
	$(MAKE) -C lib/monocypher

server: deps $(TARGETS-S)
	$(CXX) -static $(TARGETS-S) -o chaosland-server $(LNK) $(LIB)

client: deps $(TARGETS-C)
	$(MAKE) -C lib/raylib/src PLATFORM=PLATFORM_DESKTOP
	$(CXX) $(TARGETS-C) -o chaosland-client $(LNK) $(LIB) -lraylib

src/%.o: src/%.cpp
	$(CXX) $(INC) -c $< -o $@

clean:
	rm -f src/*.o
	rm -f chaosland-server
	rm -f chaosland-client
	$(MAKE) -C lib/pcg clean
	$(MAKE) -C lib/dotenv clean
	$(MAKE) -C lib/glicko2 clean
	$(MAKE) -C lib/monocypher clean
	$(MAKE) -C lib/raylib/src clean

.PHONY: all deps server client clean
