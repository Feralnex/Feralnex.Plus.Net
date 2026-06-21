#ifdef _WIN32
#include <winsock2.h>
#pragma comment(lib, "ws2_32.lib")
#elif __linux__
#include <netinet/in.h>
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
                EXPORT int32_t GetSocketProtocol()
                {
                    return SOL_SOCKET;
                }

                EXPORT int32_t GetIPProtocol()
                {
                    return IPPROTO_IP;
                }

                EXPORT int32_t GetICMPProtocol()
                {
                    return IPPROTO_ICMP;
                }

                EXPORT int32_t GetIGMPProtocol()
                {
                    return IPPROTO_IGMP;
                }

                EXPORT int32_t GetIPv4Protocol()
                {
            #ifdef _WIN32
                    return IPPROTO_IPV4;
            #elif __linux__
                    return IPPROTO_IPIP;
            #endif
                }

                EXPORT int32_t GetTCPProtocol()
                {
                    return IPPROTO_TCP;
                }

                EXPORT int32_t GetPUPProtocol()
                {
                    return IPPROTO_PUP;
                }

                EXPORT int32_t GetUDPProtocol()
                {
                    return IPPROTO_UDP;
                }

                EXPORT int32_t GetIDPProtocol()
                {
                    return IPPROTO_IDP;
                }

                EXPORT int32_t GetIPv6Protocol()
                {
                    return IPPROTO_IPV6;
                }

                EXPORT int32_t GetIPv6RoutingHeaderProtocol()
                {
                    return IPPROTO_ROUTING;
                }

                EXPORT int32_t GetIPv6FragmentHeaderProtocol()
                {
                    return IPPROTO_FRAGMENT;
                }

                EXPORT int32_t GetIPSecEncapsulatingSecurityPayloadProtocol()
                {
                    return IPPROTO_ESP;
                }

                EXPORT int32_t GetIPSecAuthenticationHeaderProtocol()
                {
                    return IPPROTO_AH;
                }

                EXPORT int32_t GetICMPv6Protocol()
                {
                    return IPPROTO_ICMPV6;
                }

                EXPORT int32_t GetIPv6NoNextHeaderProtocol()
                {
                    return IPPROTO_NONE;
                }

                EXPORT int32_t GetIPv6DestinationOptionsProtocol()
                {
                    return IPPROTO_DSTOPTS;
                }

                EXPORT int32_t GetRAWProtocol()
                {
                    return IPPROTO_RAW;
                }
            }
        }
    }
}
