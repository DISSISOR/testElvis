#ifndef TcpListener_hh_INCLUDED
#define TcpListener_hh_INCLUDED

#include <stdexcept>

#include <netinet/in.h>

#include "TcpConnection.hh"
#include "FdWrapper.hh"

class TcpListener: FdWrapper {
public:
    explicit TcpListener(int port);

    TcpListener(TcpListener&& ot) = default;
    TcpListener& operator=(TcpListener&& ot) = default;

    TcpConnection accept_connection();

private:
    static int createFd(int port);
};
#endif // TcpListener_hh_INCLUDED
