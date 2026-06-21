#ifdef _WIN32
#include <winsock2.h>
#pragma comment(lib, "ws2_32.lib")
#include <ws2ipdef.h>
#elif __linux__
#include <netinet/ip.h>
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
                EXPORT int32_t GetHopOptsIPv6Option()
                {
                    return IPV6_HOPOPTS;
                }

                EXPORT int32_t GetHdrInclIPv6Option()
                {
                    return IPV6_HDRINCL;
                }

                EXPORT int32_t GetUnicastHopsIPv6Option()
                {
                    return IPV6_UNICAST_HOPS;
                }

                EXPORT int32_t GetMulticastIFIPv6Option()
                {
                    return IPV6_MULTICAST_IF;
                }

                EXPORT int32_t GetMulticastHopsIPv6Option()
                {
                    return IPV6_MULTICAST_HOPS;
                }

                EXPORT int32_t GetMulticastLoopIPv6Option()
                {
                    return IPV6_MULTICAST_LOOP;
                }

                EXPORT int32_t GetAddMembershipIPv6Option()
                {
                    return IPV6_JOIN_GROUP;
                }

                EXPORT int32_t GetDropMembershipIPv6Option()
                {
                    return IPV6_LEAVE_GROUP;
                }

                EXPORT int32_t GetDontFragIPv6Option()
                {
                    return IPV6_DONTFRAG;
                }

                EXPORT int32_t GetPktInfoIPv6Option()
                {
                    return IPV6_PKTINFO;
                }

                EXPORT int32_t GetHopLimitIPv6Option()
                {
                    return IPV6_HOPLIMIT;
                }

                EXPORT int32_t GetChecksumIPv6Option()
                {
                    return IPV6_CHECKSUM;
                }

                EXPORT int32_t GetV6OnlyIPv6Option()
                {
                    return IPV6_V6ONLY;
                }

                EXPORT int32_t GetUnicastIFIPv6Option()
                {
                    return IPV6_UNICAST_IF;
                }

                EXPORT int32_t GetRTHdrIPv6Option()
                {
                    return IPV6_RTHDR;
                }

                EXPORT int32_t GetRecvRTHdrIPv6Option()
                {
                    return IPV6_RECVRTHDR;
                }

                EXPORT int32_t GetTClassIPv6Option()
                {
                    return IPV6_TCLASS;
                }

                EXPORT int32_t GetRecvTClassIPv6Option()
                {
                    return IPV6_RECVTCLASS;
                }

                EXPORT int32_t GetMTUDiscoverIPv6Option()
                {
                    return IPV6_MTU_DISCOVER;
                }

                EXPORT int32_t GetMTUIPv6Option()
                {
                    return IPV6_MTU;
                }

                EXPORT int32_t GetRecvErrIPv6Option()
                {
                    return IPV6_RECVERR;
                }
            }
        }
    }
}
