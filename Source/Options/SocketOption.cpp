#ifdef _WIN32
#include <winsock2.h>
#pragma comment(lib, "ws2_32.lib")
#elif __linux__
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
                EXPORT int32_t GetDebugSocketOption()
                {
                    return SO_DEBUG;
                }

                EXPORT int32_t GetAcceptConnSocketOption()
                {
                    return SO_ACCEPTCONN;
                }

                EXPORT int32_t GetReuseAddrSocketOption()
                {
                    return SO_REUSEADDR;
                }

                EXPORT int32_t GetKeepAliveSocketOption()
                {
                    return SO_KEEPALIVE;
                }

                EXPORT int32_t GetDontRouteSocketOption()
                {
                    return SO_DONTROUTE;
                }

                EXPORT int32_t GetBroadcastSocketOption()
                {
                    return SO_BROADCAST;
                }

                EXPORT int32_t GetLingerSocketOption()
                {
                    return SO_LINGER;
                }

                EXPORT int32_t GetOOBInlineSocketOption()
                {
                    return SO_OOBINLINE;
                }

                EXPORT int32_t GetSndBufSocketOption()
                {
                    return SO_SNDBUF;
                }

                EXPORT int32_t GetRcvBufSocketOption()
                {
                    return SO_RCVBUF;
                }

                EXPORT int32_t GetSndLoWatSocketOption()
                {
                    return SO_SNDLOWAT;
                }

                EXPORT int32_t GetRcvLoWatSocketOption()
                {
                    return SO_RCVLOWAT;
                }

                EXPORT int32_t GetSndTimeoSocketOption()
                {
                    return SO_SNDTIMEO;
                }

                EXPORT int32_t GetRcvTimeoSocketOption()
                {
                    return SO_RCVTIMEO;
                }

                EXPORT int32_t GetErrorSocketOption()
                {
                    return SO_ERROR;
                }

                EXPORT int32_t GetTypeSocketOption()
                {
                    return SO_TYPE;
                }
            }
        }
    }
}
