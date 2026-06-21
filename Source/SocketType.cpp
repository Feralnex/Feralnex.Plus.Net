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
                EXPORT int32_t GetStreamSocketType()
                {
                    return SOCK_STREAM;
                }

                EXPORT int32_t GetDatagramSocketType()
                {
                    return SOCK_DGRAM;
                }

                EXPORT int32_t GetRawSocketType()
                {
                    return SOCK_RAW;
                }

                EXPORT int32_t GetReliablyDeliveredMessagesSocketType()
                {
                    return SOCK_RDM;
                }

                EXPORT int32_t GetSequencedPacketSocketType()
                {
                    return SOCK_SEQPACKET;
                }
            }
        }
    }
}
