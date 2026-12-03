.SUFFIXES:
.SECONDARY:
.PHONY: all clean 

LDFLAGS= 
LIBS=
CFLAGS= -Wall -Werror -g
BUILD_DIR=../build
BIN=$(BUILD_DIR)/main

all: $(BIN)

$(BIN): main.o bitboard.o
	mkdir -p $(BUILD_DIR)
	g++ -std=c++20 $(LDFLAGS) -o $@ $^ $(LIBS)

%.o: %.cpp bitboard.h
	g++ -std=c++20 $(CFLAGS) -o $@ -c $<

clean:
	rm -f $(BIN) *.o *~

