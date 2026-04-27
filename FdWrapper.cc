#include "FdWrapper.hh"

FdWrapper::FdWrapper(FdWrapper&& ot): fd(std::exchange(ot.fd, -1) )  {}
FdWrapper& FdWrapper::operator=(FdWrapper&& ot) noexcept {
    if (this != &ot) {
        if (fd > 0) {
            close(fd);
        }
        fd = std::exchange(ot.fd, -1);
    }
    return *this;
}

FdWrapper::~FdWrapper() {
    if( fd > 0 ) {
        ::close(fd);
    }
}
