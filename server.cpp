#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <thread> // Added for thread ID
#include "ThreadPool.hpp"

const int PORT = 8080;
const int BUFFER_SIZE = 1024;
const int THREAD_POOL_SIZE = 4;

void handle_client(int client_fd) {
    char buffer[BUFFER_SIZE] = {0};
    
    ssize_t bytes_read = read(client_fd, buffer, BUFFER_SIZE);
    if (bytes_read < 0) {
        perror("read failed");
        close(client_fd);
        return;
    }

    std::istringstream request_stream(buffer);
    std::string method, path, version;
    request_stream >> method >> path >> version;

    // --- LOGGING ADDED HERE ---
    // This prints the thread ID to the terminal
    std::cout << "Thread " << std::this_thread::get_id() 
              << " handling request: " << path << std::endl;
    // --------------------------

    if (path == "/") path = "/index.html";
    if (!path.empty() && path[0] == '/') path = path.substr(1);

    std::ifstream file(path);
    std::string response;

    if (file.good()) {
        std::stringstream content;
        content << file.rdbuf();
        std::string body = content.str();
        response = "HTTP/1.1 200 OK\r\n"
                   "Content-Type: text/html\r\n"
                   "Content-Length: " + std::to_string(body.length()) + "\r\n"
                   "\r\n" + body;
    } else {
        std::string body = "<h1>404 Not Found</h1>";
        response = "HTTP/1.1 404 Not Found\r\n"
                   "Content-Type: text/html\r\n"
                   "Content-Length: " + std::to_string(body.length()) + "\r\n"
                   "\r\n" + body;
    }

    send(client_fd, response.c_str(), response.size(), 0);
    close(client_fd);
}

int main() {
    int server_fd;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    ThreadPool pool(THREAD_POOL_SIZE);
    std::cout << "Server started on port " << PORT << "\n";

    while (true) {
        int new_socket;
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("accept");
            continue;
        }

        pool.enqueue([new_socket] {
            handle_client(new_socket);
        });
    }

    return 0;
}
