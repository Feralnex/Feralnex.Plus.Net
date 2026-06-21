#ifdef _WIN32
#include <winsock2.h>
#pragma comment(lib, "ws2_32.lib")
#elif __linux__
#include <cstdint>
#include <sys/socket.h>
#endif
#include <type_traits>
#include <Headers/Macros.h>

namespace Feralnex
{
    namespace Plus
    {
        namespace Net
        {
            extern "C"
            {
                EXPORT uint16_t GetUnspecifiedAddressFamily()
                {
                    return AF_UNSPEC;
                }

                EXPORT uint16_t GetIPv4AddressFamily()
                {
                    return AF_INET;
                }

                EXPORT uint16_t GetIPv6AddressFamily()
                {
                    return AF_INET6;
                }
            }
        }
    }
}
