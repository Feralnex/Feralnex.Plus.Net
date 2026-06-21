#ifdef __linux__
#include <cstddef>
#endif
#include <Headers/Macros.h>

#include "../../Headers/Contexts/AcceptContext.h"

namespace Feralnex
{
    namespace Plus
    {
        namespace Net
        {
            extern "C"
            {
                EXPORT AcceptContext* NewAcceptContext(int endPointLength)
                {
    #ifdef _WIN32
                    return new AcceptContext(endPointLength);
    #elif __linux__
                    return new AcceptContext();
    #endif
                }

                EXPORT void DeleteAcceptContext(AcceptContext *context)
                {
                    delete context;
                }

                EXPORT int GetAcceptContextRemoteSocketOffset()
                {
                    return offsetof(AcceptContext, RemoteSocket);
                }

                EXPORT int GetAcceptContextLocalEndPointOffset()
                {
                    return offsetof(AcceptContext, LocalEndPoint);
                }
            }
        }
    }
}
