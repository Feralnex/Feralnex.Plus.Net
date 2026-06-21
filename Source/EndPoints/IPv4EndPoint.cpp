#ifdef _WIN32
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
#elif __linux__
#include <cstddef>
#include <arpa/inet.h>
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
                EXPORT int GetIPv4EndPointMinimumSize()
                {
                    return sizeof(sockaddr_in);
                }

                EXPORT bool TryParseIPv4Address(const char *address, uint8_t *ipAddress, int *resultCode)
                {
                    *resultCode = inet_pton(AF_INET, address, ipAddress);
                
                    return *resultCode == 1;
                }

                EXPORT int GetIPv4EndPointAddressFamilyOffset()
                {
                    return offsetof(sockaddr_in, sin_family);
                }

                EXPORT int GetIPv4EndPointPortOffset()
                {
                    return offsetof(sockaddr_in, sin_port);
                }

                EXPORT int GetIPv4EndPointAddressOffset()
                {
                    return offsetof(sockaddr_in, sin_addr);
                }
            }
        }
    }
}
