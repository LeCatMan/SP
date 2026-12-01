#!/bin/bash
RAYLIB=raylib-5.5_win64_mingw-w64

x86_64-w64-mingw32-gcc main.c \
    -I$RAYLIB/include -L$RAYLIB/lib \
    -lraylib -lopengl32 -lgdi32 -lwinmm \
    -static -o main.exe