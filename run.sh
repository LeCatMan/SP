#!/bin/bash
RAYLIB=raylib-5.5_linux_amd64

gcc main.c \
    -I$RAYLIB/include \
    $RAYLIB/lib/libraylib.a \
    -lm -ldl -lpthread -lGL -lX11 -o main && ./main