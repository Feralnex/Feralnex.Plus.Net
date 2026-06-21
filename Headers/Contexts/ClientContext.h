#pragma once

#include "SocketContext.h"

namespace Feralnex
{
    namespace Plus
    {
        namespace Net
        {
            struct ClientContext : public SocketContext
            {
#ifdef _WIN32
                WSABUF Buffer;
                unsigned long Flags;
                unsigned long BytesTransferred;
#elif __linux__
                iovec Buffer {};
                int Flags;
                int BytesTransferred;
#endif

                void HandleCompletionEvent(const Entry *entry) override
                {
                    SocketContext::HandleCompletionEvent(entry);

#ifdef _WIN32
                    BytesTransferred = entry->dwNumberOfBytesTransferred;
#elif __linux__
                    BytesTransferred = static_cast<int>((*entry)->res);
#endif
                }
            };
        }
    }
}