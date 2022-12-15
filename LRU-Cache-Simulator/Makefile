# Note: requires a 64-bit x86-64 system 
CC = gcc
CFLAGS = -Wall -std=gnu99 -m64 -g

all: csim

csim: csim.c
	$(CC) $(CFLAGS) -o csim csim.c -lm 

clean:
	rm -f csim *.o .csim_results