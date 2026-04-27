#include "TcpListener.hh"
TcpListener::TcpListener(int port): FdWrapper(createFd(port)) {
}

TcpConnection TcpListener::accept_connection() {
    int client_fd = ::accept(fd, nullptr, nullptr);
    if (client_fd < 0) {
        throw std::runtime_error("Failed to accept connection");
    }
    return TcpConnection(client_fd);
}

int TcpListener::createFd(int port) {
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) {
        throw std::runtime_error("Failed to create socket");
    }

    int opt = 1;
    if (setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        throw std::runtime_error("Failed to set socket options");
    }

    ::sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    if (::bind(fd, (sockaddr*)&addr, sizeof(addr)) < 0) {
        throw std::runtime_error("Не удалось привязать сокет");
    }

    if (::listen(fd, SOMAXCONN) < 0) {
        throw std::runtime_error("Не удалось начать слушать на сокете");
    }
    return fd;
}
