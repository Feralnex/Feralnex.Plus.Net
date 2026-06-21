#ifdef _WIN32
#include <winsock2.h>
#pragma comment(lib, "ws2_32.lib")
#elif __linux__
#include <cerrno>
#include <cstdint>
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
                EXPORT int32_t GetNotConnectedSocketError()
                {
            #ifdef _WIN32
                    return WSAENOTCONN;
            #elif __linux__
                    return ENOTCONN;
            #endif
                }
            }
        }
    }
}
