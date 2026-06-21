#ifdef __linux__
#include <cstddef>
#endif
#include <Headers/Macros.h>

#include "../../Headers/Contexts/ClientContext.h"

namespace Feralnex
{
    namespace Plus
    {
        namespace Net
        {
            extern "C"
            {
                EXPORT ClientContext* NewClientContext()
                {
                    return new ClientContext();
                }

                EXPORT void DeleteClientContext(ClientContext *context)
                {
                    delete context;
                }

                EXPORT int GetClientContextLengthOffset()
                {
    #ifdef _WIN32
                    return offsetof(ClientContext, Buffer);
    #elif __linux__
                    return offsetof(ClientContext, Buffer) + offsetof(iovec, iov_len);
    #endif
                }

                EXPORT int GetClientContextLengthSize()
                {
    #ifdef _WIN32
                    return sizeof(ClientContext::Buffer.len);
    #elif __linux__
                    return sizeof(iovec::iov_len);
    #endif
                }

                EXPORT int GetClientContextBufferOffset()
                {
    #ifdef _WIN32
                    return GetClientContextLengthOffset() + offsetof(WSABUF, buf);
    #elif __linux__
                    return offsetof(ClientContext, Buffer) + offsetof(iovec, iov_base);
    #endif
                }

                EXPORT int GetClientContextFlagsOffset()
                {
                    return offsetof(ClientContext, Flags);
                }

                EXPORT int GetClientContextBytesTransferredOffset()
                {
                    return offsetof(ClientContext, BytesTransferred);
                }
            }
        }
    }
}
