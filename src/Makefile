.SUFFIXES:
.SECONDARY:
.PHONY: all clean 

LDFLAGS= 
LIBS=
CFLAGS= -Wall -Werror -g
BIN=main

all: $(BIN)

main: main.o bitboard.o
	g++ -std=c++20 $(LDFLAGS) -o $@ $^ $(LIBS)

%.o: %.cpp bitboard.h
	g++ -std=c++20 $(CFLAGS) -o $@ -c $<

clean:
	rm -f $(BIN) *.o *~

