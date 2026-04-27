#ifndef TcpConnection_hh_INCLUDED
#define TcpConnection_hh_INCLUDED

#include "FdWrapper.hh"

class TcpConnection : public FdWrapper {
public:
    TcpConnection() = delete;

    explicit TcpConnection(int fd_);

    TcpConnection(TcpConnection&& ot) = default;
    TcpConnection& operator=(TcpConnection&& ot) = default;

    ssize_t send(const void* buf, size_t len);

    ssize_t recv(void* buf, size_t len);
};
#endif // TcpConnection_hh_INCLUDED
