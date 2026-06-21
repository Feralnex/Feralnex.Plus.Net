#pragma once

#include "ConnectContext.h"

namespace Feralnex
{
    namespace Plus
    {
        namespace Net
        {
            struct AcceptContext : public ConnectContext
            {
                Socket* RemoteSocket;
                sockaddr *LocalEndPoint = nullptr;
#ifdef _WIN32
                WSABUF Buffer {};
                LPFN_GETACCEPTEXSOCKADDRS GetAcceptExSockaddrs = nullptr;

                AcceptContext(int endPointLength)
                {
                    int bufferSize = (endPointLength + 16) * 2;

                    Buffer.buf = new CHAR[bufferSize];
                    Buffer.len = static_cast<ULONG>(bufferSize);
                }
#endif

                void HandleCompletionEvent(const Entry *entry) override
                {
                    SocketContext::HandleCompletionEvent(entry);
                    
                    if (!CompletedSuccessfully)
                        return;
#ifdef _WIN32
                    sockaddr *localEndPoint = nullptr, *remoteEndPoint = nullptr;

                    setsockopt(*RemoteSocket, SOL_SOCKET, SO_UPDATE_ACCEPT_CONTEXT,
                        (Byte*)Descriptor,  sizeof(Socket));

                    GetAcceptExSockaddrs(Buffer.buf, 0, Buffer.len / 2, Buffer.len / 2,
                        &localEndPoint, &EndPointLength, &remoteEndPoint, &EndPointLength
                    );

                    memcpy(LocalEndPoint, localEndPoint, EndPointLength);
                    memcpy(EndPoint, remoteEndPoint, EndPointLength);
#elif __linux__
                    *RemoteSocket = (*entry)->res;
                    getsockname(*RemoteSocket, LocalEndPoint, &EndPointLength);
#endif
                }
            };
        }
    }
}