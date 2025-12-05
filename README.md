Multithreaded HTTP Server in C++

A high-performance, lightweight HTTP server implemented from scratch in C++17 using low-level POSIX system calls. This project demonstrates a deep understanding of Operating System concepts, specifically networking (sockets), multithreading, and concurrency control without relying on external frameworks like Boost or CPPRestSDK.

🚀 Features

Custom Thread Pool: Implements a fixed-size pool of worker threads to handle requests, preventing system thrashing and reducing thread creation overhead.

Zero External Dependencies: Built using only the C++ Standard Library (<thread>, <mutex>, <condition_variable>) and native Linux headers (<sys/socket.h>, <netinet/in.h>).

Thread Safety: Uses std::mutex and std::condition_variable to implement a thread-safe task queue (Producer-Consumer pattern).

Static File Serving: Capable of serving HTML, CSS, and other static assets.

Logging: Real-time console logging showing thread ID assignment for request handling.

🛠️ Architecture

The server uses an Event-Driven, Pre-Threaded architecture:

Main Thread (Producer): * Initializes the socket (socket, bind, listen).

Enter an infinite loop blocking on accept().

When a connection arrives, it pushes the client file descriptor into a Task Queue.

Thread Pool (Consumers):

N threads (default: 4) are spawned at startup.

Threads sleep on a condition_variable when the queue is empty (avoiding busy-wait).

When a task is added, a thread wakes up, locks the queue, retrieves the socket, and processes the HTTP request.

📋 Prerequisites

OS: Linux or WSL2 (Windows Subsystem for Linux)

Compiler: G++ (GCC) supporting C++17

Build Tool: Make

🔧 Build & Run

Clone the repository

git clone [https://github.com/YOUR_USERNAME/cpp-multithreaded-server.git](https://github.com/YOUR_USERNAME/cpp-multithreaded-server.git)
cd cpp-multithreaded-server


Compile

make


Run the Server

./server


Test
Open your browser and navigate to http://localhost:8080.

💻 Code Structure

server.cpp: Main entry point. Handles socket initialization and the main event loop.

ThreadPool.hpp: Header-only implementation of the thread pool class, managing worker threads and the task queue.

Makefile: Build script.

🧠 Key Technical Concepts Demonstrated

POSIX Networking: Raw manipulation of file descriptors and socket structures (sockaddr_in).

Concurrency: Handling Race Conditions using Mutex locks (std::unique_lock) and signaling (notify_one).

Memory Management: RAII principles used for lock management; careful handling of raw pointers/file descriptors.

System Calls: Direct interaction with the Linux kernel via read, write, close, setsockopt.

🔜 Future Improvements

Implement Keep-Alive connections.

Add support for POST requests.

Implement a robust HTTP parser.
