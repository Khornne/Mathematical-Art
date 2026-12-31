CC=gcc
CFLAGS= --std=c99 -Wall -Wextra -g -lm -I include/
LDFLAGS= -lraylib -lm -lGL -lpthread -ldl -lrt -lX11 

all:
	${CC} ${CFLAGS} main.c -o flock ${LDFLAGS}



clean:
	rm -f flock
