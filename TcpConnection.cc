#include "TcpConnection.hh"

TcpConnection::TcpConnection(int fd_) : FdWrapper(fd_) {}

ssize_t TcpConnection::send(const void* buf, size_t len) {
    return ::send(fd, buf, len, 0);
}

ssize_t TcpConnection::recv(void* buf, size_t len) {
    return ::recv(fd, buf, len, 0);
}
