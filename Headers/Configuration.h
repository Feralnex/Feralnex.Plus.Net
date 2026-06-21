#pragma once

#ifdef _WIN32
#include <shared_mutex>
#endif

#include "Types.h"

namespace Feralnex
{
    namespace Plus
    {
        namespace Net
        {
            struct Configuration
            {
            public:
                uint16_t AddressFamily;
                int32_t SocketType;
                int32_t Protocol;

            #ifdef _WIN32
                LPFN_ACCEPTEX AcceptEx = nullptr;
                LPFN_GETACCEPTEXSOCKADDRS GetAcceptExSockaddrs = nullptr;
                LPFN_CONNECTEX ConnectEx = nullptr;
                LPFN_DISCONNECTEX DisconnectEx = nullptr;

                mutable std::shared_mutex Lock;
            #endif

                Configuration(int16_t addressFamily, int32_t socketType, int32_t protocol)
                {
                    AddressFamily = addressFamily;
                    SocketType = socketType;
                    Protocol = protocol;
                }
            };
        }
    }
}