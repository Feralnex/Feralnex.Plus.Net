#ifdef __linux__
#include <cstdint>
#endif
#include <Headers/Macros.h>

#include "../Headers/Configuration.h"

namespace Feralnex
{
    namespace Plus
    {
        namespace Net
        {
            extern "C"
            {
                EXPORT Configuration* NewConfiguration(uint16_t addressFamily, int32_t socketType, int32_t protocol)
                {
                    return new Configuration(addressFamily, socketType, protocol);
                }

                EXPORT int GetConfigurationAddressFamilyOffset()
                {
                    return offsetof(Configuration, AddressFamily);
                }

                EXPORT int GetConfigurationSocketTypeOffset()
                {
                    return offsetof(Configuration, SocketType);
                }

                EXPORT int GetConfigurationProtocolOffset()
                {
                    return offsetof(Configuration, Protocol);
                }
            }
        }
    }
}
