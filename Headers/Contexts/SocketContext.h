#pragma once

#include "../Types.h"

namespace Feralnex
{
    namespace Plus
    {
        namespace Net
        {
            struct SocketContext
            {
#ifdef _WIN32
                OVERLAPPED Overlapped = {};
#endif
                Socket *Descriptor;
                bool CompletedSynchronously = false;
                bool CompletedSuccessfully = false;
                int ErrorCode = 0;

                virtual void HandleCompletionEvent(const Entry *entry)
                {
#ifdef _WIN32
                    DWORD bytes = 0;
                    DWORD flags = 0;

                    CompletedSynchronously = false;
                    CompletedSuccessfully = WSAGetOverlappedResult(*Descriptor,
                        &Overlapped, &bytes, FALSE, &flags);

                    if (!CompletedSuccessfully)
                        ErrorCode = WSAGetLastError();
#elif __linux__
                    CompletedSynchronously = false;
                    CompletedSuccessfully = (*entry)->res >= 0;

                    if (!CompletedSuccessfully)
                        ErrorCode = -(*entry)->res;
#endif
                }

                virtual ~SocketContext() = default;
            };
        }
    }
}