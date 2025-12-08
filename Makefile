include config.mk

GCC = gcc
LIBS = ${CHESS_LIBS}
INCLUDES = ${CHESS_INCLUDES}
EXT_FILES = ${CHESS_EXT_FILES}
CFLAGS = -Wall -Wextra -ggdb

SRC_FILES = $(wildcard src/*.c)
OBJ_FILES = $(patsubst src/%.c, bin/%.o, $(SRC_FILES))

all: bin/chris-chess

bin/%.o: src/%.c | bin
	${GCC} -c $< -o $@ ${LIBS} ${CFLAGS} ${INCLUDES}

bin/chris-chess: $(OBJ_FILES) | bin copy_shader
	${GCC} $^ -o $@ ${LIBS} ${CFLAGS} ${INCLUDES} ${EXT_FILES}

bin:
	mkdir -p bin

clean:
	rm -rf bin/*.o bin/chris-chess
	rm -rf bin/shader

copy_shader:
	cp -R src/shader ./bin/shader

run:
	cd bin && ./chris-chess

.PHONY: all clean