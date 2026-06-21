#ifdef __linux__
#include <cstddef>
#endif
#include <Headers/Macros.h>

#include "../../Headers/Contexts/ConnectContext.h"

namespace Feralnex
{
    namespace Plus
    {
        namespace Net
        {
            extern "C"
            {
                EXPORT ConnectContext* NewConnectContext()
                {
                    return new ConnectContext();
                }

                EXPORT void DeleteConnectContext(ConnectContext *context)
                {
                    delete context;
                }

                EXPORT int GetConnectContextEndPointOffset()
                {
                    return offsetof(ConnectContext, EndPoint);
                }

                EXPORT int GetConnectContextEndPointLengthOffset()
                {
                    return offsetof(ConnectContext, EndPointLength);
                }
            }
        }
    }
}
