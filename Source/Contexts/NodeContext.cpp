#ifdef __linux__
#include <cstddef>
#endif
#include <Headers/Macros.h>

#include "../../Headers/Contexts/NodeContext.h"

namespace Feralnex
{
    namespace Plus
    {
        namespace Net
        {
            extern "C"
            {
                EXPORT NodeContext* NewNodeContext()
                {
                    return new NodeContext();
                }

                EXPORT void DeleteNodeContext(NodeContext *context)
                {
                    delete context;
                }

                EXPORT int GetNodeContextEndPointOffset()
                {
    #ifdef _WIN32
                    return offsetof(NodeContext, EndPoint);
    #elif __linux__
                    return offsetof(NodeContext, MessageHeader) + offsetof(msghdr, msg_name);
    #endif
                }

                EXPORT int GetNodeContextEndPointLengthOffset()
                {
    #ifdef _WIN32
                    return offsetof(NodeContext, EndPointLength);
    #elif __linux__
                    return offsetof(NodeContext, MessageHeader) + offsetof(msghdr, msg_namelen);
    #endif
                }
            }
        }
    }
}
