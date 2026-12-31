CC=gcc
CFLAGS= --std=c99 -Wall -Wextra -g -lm
LDFLAGS= -lraylib -lm -lGL -lpthread -ldl -lrt -lX11

all: main.c
	${CC} ${CFLAGS} main.c -o fractal_tree ${LDFLAGS}


