#ifdef _WIN32
#include <winsock2.h>
#pragma comment(lib, "ws2_32.lib")
#include <ws2ipdef.h>
#elif __linux__
#include <netinet/tcp.h>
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
                EXPORT int32_t GetNoDelayTCPOption()
                {
                    return TCP_NODELAY;
                }

                EXPORT int32_t GetKeepAliveTCPOption()
                {
                    return TCP_KEEPIDLE;
                }

                EXPORT int32_t GetKeepCntTCPOption()
                {
                    return TCP_KEEPCNT;
                }

                EXPORT int32_t GetKeepIntvlTCPOption()
                {
                    return TCP_KEEPINTVL;
                }

                EXPORT int32_t GetFastOpenTCPOption()
                {
                    return TCP_FASTOPEN;
                }

                EXPORT int32_t GetTimestampTCPOption()
                {
                #ifdef _WIN32
                    return TCP_TIMESTAMPS;
                #elif __linux__
                    return TCP_TIMESTAMP;
                #endif
                }
            }
        }
    }
}
