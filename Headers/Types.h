#pragma once

#ifdef _WIN32
#include <winsock2.h>
#pragma comment(lib, "Ws2_32.lib")
#include <mswsock.h>
#pragma comment(lib, "Mswsock.lib")
#elif __linux__
#include <liburing.h>
#include <sys/socket.h>
#endif
#include <Headers/Types.h>

namespace Feralnex
{
    namespace Plus
    {
        namespace Net
        {
#ifdef _WIN32
            typedef SOCKET Socket;
            typedef int SocketLength;
            typedef OVERLAPPED_ENTRY Entry;
            typedef Entry *Entries;
#elif __linux__
            typedef int Socket;
            typedef socklen_t SocketLength;
            typedef io_uring_cqe *Entry;
            typedef Entry *Entries;
#endif
        }
    }
}