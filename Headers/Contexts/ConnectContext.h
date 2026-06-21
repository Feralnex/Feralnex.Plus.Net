#pragma once

#include "SocketContext.h"

namespace Feralnex
{
    namespace Plus
    {
        namespace Net
        {
            struct ConnectContext : public SocketContext
            {
                sockaddr *EndPoint = nullptr;
                SocketLength EndPointLength;
            };
        }
    }
}