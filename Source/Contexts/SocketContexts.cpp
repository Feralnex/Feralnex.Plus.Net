#ifdef __linux__
#include <cstddef>
#endif
#include <Headers/Macros.h>

#include "../../Headers/Contexts/SocketContexts.h"

namespace Feralnex
{
    namespace Plus
    {
        namespace Net
        {
            extern "C"
            {
                EXPORT SocketContexts* NewSocketContexts(int length)
                {
                    return new SocketContexts(length);
                }

                EXPORT void DeleteSocketContexts(SocketContexts *contexts)
                {
                    delete contexts;
                }
            
                EXPORT int GetSocketContextsLengthOffset()
                {
                    return offsetof(SocketContexts, Length);
                }

                EXPORT int GetSocketContextsEventCountOffset()
                {
                    return offsetof(SocketContexts, EventCount);
                }
            }
        }
    }
}
