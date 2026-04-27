#ifndef FdWrapper_hh_INCLUDED
#define FdWrapper_hh_INCLUDED

#include <utility>

#include <unistd.h>
#include <sys/socket.h>

class FdWrapper {
public:
    explicit FdWrapper(int fd): fd(fd) {}

    FdWrapper(const FdWrapper& ot) = delete;
    FdWrapper& operator=(const FdWrapper& ot) = delete;
    FdWrapper(FdWrapper&& ot);
    FdWrapper& operator=(FdWrapper&& ot) noexcept;
    ~FdWrapper();
protected:
    int fd;
};

#endif // FdWrapper_hh_INCLUDED
