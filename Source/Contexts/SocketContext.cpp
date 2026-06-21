#ifdef __linux__
#include <cstddef>
#endif
#include <Headers/Macros.h>

#include "../../Headers/Contexts/SocketContext.h"

namespace Feralnex
{
    namespace Plus
    {
        namespace Net
        {
            extern "C"
            {
                EXPORT SocketContext* NewSocketContext()
                {
                    return new SocketContext();
                }

                EXPORT void DeleteSocketContext(SocketContext *context)
                {
                    delete context;
                }

                EXPORT int GetSocketContextDescriptorOffset()
                {
                    return offsetof(SocketContext, Descriptor);
                }

                EXPORT int GetSocketContextCompletedSynchronouslyOffset()
                {
                    return offsetof(SocketContext, CompletedSynchronously);
                }

                EXPORT int GetSocketContextCompletedSuccessfullyOffset()
                {
                    return offsetof(SocketContext, CompletedSuccessfully);
                }

                EXPORT int GetSocketContextErrorCodeOffset()
                {
                    return offsetof(SocketContext, ErrorCode);
                }
            }
        }
    }
}
