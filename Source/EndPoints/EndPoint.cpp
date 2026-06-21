#ifdef _WIN32
#include <winsock2.h>
#pragma comment(lib, "ws2_32.lib")
#elif __linux__
#include <cstddef>
#include <sys/socket.h>
#endif
#include <Headers/Macros.h>

namespace Feralnex
{
    namespace Plus
    {
        namespace Net
        {
            extern "C"
            {
                EXPORT int GetEndPointMinimumSize()
                {
                    return sizeof(sockaddr);
                }

                EXPORT int GetEndPointAddressFamilyOffset()
                {
                    return offsetof(sockaddr, sa_family);
                }
            }
        }
    }
}
