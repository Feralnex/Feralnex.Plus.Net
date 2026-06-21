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
                EXPORT int32_t GetOptionsIPv4Option()
                {
                    return IP_OPTIONS;
                }

                EXPORT int32_t GetHdrInclIPv4Option()
                {
                    return IP_HDRINCL;
                }

                EXPORT int32_t GetTOSIPv4Option()
                {
                    return IP_TOS;
                }

                EXPORT int32_t GetTTLIPv4Option()
                {
                    return IP_TTL;
                }

                EXPORT int32_t GetMulticastIFIPv4Option()
                {
                    return IP_MULTICAST_IF;
                }

                EXPORT int32_t GetMulticastTTLIPv4Option()
                {
                    return IP_MULTICAST_TTL;
                }

                EXPORT int32_t GetMulticastLoopIPv4Option()
                {
                    return IP_MULTICAST_LOOP;
                }

                EXPORT int32_t GetAddMembershipIPv4Option()
                {
                    return IP_ADD_MEMBERSHIP;
                }

                EXPORT int32_t GetDropMembershipIPv4Option()
                {
                    return IP_DROP_MEMBERSHIP;
                }

                EXPORT int32_t GetAddSourceMembershipIPv4Option()
                {
                    return IP_ADD_SOURCE_MEMBERSHIP;
                }

                EXPORT int32_t GetDropSourceMembershipIPv4Option()
                {
                    return IP_DROP_SOURCE_MEMBERSHIP;
                }

                EXPORT int32_t GetBlockSourceIPv4Option()
                {
                    return IP_BLOCK_SOURCE;
                }

                EXPORT int32_t GetUnblockSourceIPv4Option()
                {
                    return IP_UNBLOCK_SOURCE;
                }

                EXPORT int32_t GetPktInfoIPv4Option()
                {
                    return IP_PKTINFO;
                }

                EXPORT int32_t GetRecvTTLIPv4Option()
                {
                    return IP_RECVTTL;
                }

                EXPORT int32_t GetUnicastIFIPv4Option()
                {
                    return IP_UNICAST_IF;
                }

                EXPORT int32_t GetRecvTOSIPv4Option()
                {
                    return IP_RECVTOS;
                }

                EXPORT int32_t GetMTUDiscoverIPv4Option()
                {
                    return IP_MTU_DISCOVER;
                }

                EXPORT int32_t GetMTUIPv4Option()
                {
                    return IP_MTU;
                }

                EXPORT int32_t GetRecvErrIPv4Option()
                {
                    return IP_RECVERR;
                }
            }
        }
    }
}
