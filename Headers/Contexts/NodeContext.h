#pragma once

#include "ClientContext.h"

namespace Feralnex
{
    namespace Plus
    {
        namespace Net
        {
            struct NodeContext : ClientContext
            {
#ifdef _WIN32
                sockaddr *EndPoint = nullptr;
                SocketLength EndPointLength;
#elif __linux__
                msghdr MessageHeader {};

                NodeContext()
                {
                    MessageHeader.msg_iov = &Buffer;
                    MessageHeader.msg_iovlen = 1;
                }
#endif
            };
        }
    }
}