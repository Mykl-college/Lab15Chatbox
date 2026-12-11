CFLAGS=-c -g -Wall -Werror 
CC=gcc
LDLIBS  = -lm -lpthread

all: ChatServer ChatClient

ChatServer: ChatServer.o
	$(CC) -o server ChatServer.o $(LDLIBS)

ChatClient: ChatClient.o
	$(CC) -o client ChatClient.o $(LDLIBS)

clean:
	rm -f *.o server client

%.o: %.c
	$(CC) $(CFLAGS) -o $@ $<