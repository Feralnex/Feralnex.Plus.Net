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
                EXPORT int GetIPv6EndPointMinimumSize()
                {
                    return sizeof(sockaddr_in6);
                }

                EXPORT bool TryParseIPv6Address(const char *address, uint8_t *ipAddress, int *resultCode)
                {
                    *resultCode = inet_pton(AF_INET6, address, ipAddress);

                    return *resultCode == 1;
                }
            
                EXPORT int GetIPv6EndPointAddressFamilyOffset()
                {
                    return offsetof(sockaddr_in6, sin6_family);
                }

                EXPORT int GetIPv6EndPointPortOffset()
                {
                    return offsetof(sockaddr_in6, sin6_port);
                }

                EXPORT int GetIPv6EndPointFlowInformationOffset()
                {
                    return offsetof(sockaddr_in6, sin6_flowinfo);
                }

                EXPORT int GetIPv6EndPointAddressOffset()
                {
                    return offsetof(sockaddr_in6, sin6_addr);
                }

                EXPORT int GetIPv6EndPointScopeIdOffset()
                {
                    return offsetof(sockaddr_in6, sin6_scope_id);
                }
            }
        }
    }
}
