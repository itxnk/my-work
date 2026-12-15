#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstring>
#include <iostream>
#include <string>

int main() {
    const int port = 8080;

    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        std::cerr << "Could not create socket\n";
        return 1;
    }

    int reuse = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);

    if (bind(server_fd, reinterpret_cast<sockaddr*>(&address), sizeof(address)) < 0) {
        std::cerr << "Could not bind to port " << port << "\n";
        close(server_fd);
        return 1;
    }

    if (listen(server_fd, 10) < 0) {
        std::cerr << "Could not start listening\n";
        close(server_fd);
        return 1;
    }

    const std::string page = R"HTML(<!doctype html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>NK's Kubernetes Website</title>
  <style>
    body { margin: 0; min-height: 100vh; display: grid; place-items: center;
           font-family: Arial, sans-serif; background: #101827; color: #f8fafc; }
    main { max-width: 650px; margin: 24px; padding: 42px; text-align: center;
           background: #1e293b; border-radius: 18px; box-shadow: 0 15px 45px #0005; }
    h1 { color: #38bdf8; }
    p { line-height: 1.7; color: #cbd5e1; }
    .tag { display: inline-block; padding: 9px 14px; border-radius: 20px;
           background: #064e3b; color: #a7f3d0; }
  </style>
</head>
<body>
  <main>
    <span class="tag">C++ Web Server</span>
    <h1>Hello! This is NK.</h1>
    <p>My C++ application is running inside a Docker container on Kubernetes.</p>
    <p>Hey .. u</p>
    <p>Hi sir this is me nk and my friend ali and his father.</p>
  </main>
</body>
</html>)HTML";

    std::cout << "NK website listening on port " << port << "\n";

    while (true) {
        int client_fd = accept(server_fd, nullptr, nullptr);
        if (client_fd < 0) {
            continue;
        }

        const std::string response =
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/html; charset=utf-8\r\n"
            "Content-Length: " + std::to_string(page.size()) + "\r\n"
            "Connection: close\r\n"
            "\r\n" + page;

        send(client_fd, response.c_str(), response.size(), 0);
        close(client_fd);
    }

    close(server_fd);
    return 0;
}
