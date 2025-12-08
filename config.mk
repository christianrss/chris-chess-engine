CHESS_LIBS = $(shell pkg-config --cflags sdl2)
CHESS_INCLUDES = $(shell pkg-config --libs sdl2) -Ilib/glad/include -Isrc/include
CHESS_EXT_FILES=lib/glad/src/glad.c