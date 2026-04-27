#include <thread>
#include <utility>

#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#include "TcpListener.hh"

class Client {
public:
    Client(TcpConnection&& conn): conn(std::move(conn)) {}
    void operator()() {
        char buffer[1024];
        for(;;) {
            ssize_t n = conn.recv(buffer, std::size(buffer) - 1);
            if (n <= 0) {
                return;
            }
            buffer[n] = 0;
            for (ssize_t i{}; i < n/2; ++i) {
                std::swap(buffer[i], buffer[n - 1 - i]);
            }
            if (conn.send(buffer, n) <= 0) {
                return;
            }
        }
    }
private:
    TcpConnection conn;
};


int main() {
    TcpListener listener(5050);
    for(;;) {
        TcpConnection conn = listener.accept_connection();
        std::thread processor(Client(std::move(conn)));
        processor.detach();
    }
}
