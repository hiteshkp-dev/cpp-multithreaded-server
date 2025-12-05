CC = g++
CFLAGS = -std=c++17 -pthread -Wall -Wextra

all: server

server: server.cpp ThreadPool.hpp
	$(CC) $(CFLAGS) server.cpp -o server

clean:
	rm -f server
