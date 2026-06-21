#include <Headers/Macros.h>

#include "../../../Headers/IOHandle.h"
#include "../../../Headers/Configuration.h"
#include "../../../Headers/Contexts/AcceptContext.h"

namespace Feralnex
{
    namespace Plus
    {
        namespace Net
        {
            extern "C"
            {
                EXPORT bool TryListen(Socket *descriptor, int pendingQueue, int *errorCode)
                {
                    int returnValue = listen(*descriptor, pendingQueue);
    #ifdef _WIN32
                    bool success = returnValue != SOCKET_ERROR;

                    if (!success)
                        *errorCode = WSAGetLastError();
    #elif __linux__
                    bool success = returnValue != -1;

                    if (!success)
                        *errorCode = errno;
    #endif

                    return success;
                }

                EXPORT bool TryAccept(Socket *descriptor, Socket *clientDescriptor, sockaddr *localEndPoint, sockaddr *remoteEndPoint, SocketLength endPointSize, int *errorCode)
                {
                    *clientDescriptor = accept(*descriptor, remoteEndPoint, &endPointSize);

    #ifdef _WIN32
                    bool success = *clientDescriptor != INVALID_SOCKET;

                    if (!success)
                        *errorCode = WSAGetLastError();
    #elif __linux__
                    bool success = *clientDescriptor != -1;

                    if (!success)
                        *errorCode = errno;
    #endif
                    else
                        getsockname(*clientDescriptor, localEndPoint, &endPointSize);

                    return success;
                }

    #if __linux__
                void BeginAcceptOnLinux(IOHandle handle, AcceptContext *context)
                {
                    io_uring* ring;
                    handle->SubmissionQueue.wait_dequeue(ring);
                    io_uring_sqe* sqe = io_uring_get_sqe(ring);
                    bool success = sqe != nullptr;

                    while(!success)
                    {
                        handle->SubmissionQueue.enqueue(ring);
                        handle->SubmissionQueue.wait_dequeue(ring);
                        sqe = io_uring_get_sqe(ring);
                        success = sqe != nullptr;
                    }

                    io_uring_prep_accept(sqe, *context->Descriptor, context->EndPoint, &context->EndPointLength, 0);
                    io_uring_sqe_set_data(sqe, context);
                    io_uring_submit(ring);

                    handle->SubmissionQueue.enqueue(ring);
                }
    #endif

                EXPORT void BeginAccept(IOHandle handle, Configuration *configuration, AcceptContext *context)
                {
    #ifdef _WIN32
                    *context->RemoteSocket = WSASocket(configuration->AddressFamily, configuration->SocketType, configuration->Protocol, nullptr, 0, WSA_FLAG_OVERLAPPED);

                    if (*context->RemoteSocket == INVALID_SOCKET)
                    {
                        context->CompletedSynchronously = true;
                        context->CompletedSuccessfully = false;
                        context->ErrorCode = WSAGetLastError();

                        return;
                    }

                    context->GetAcceptExSockaddrs = configuration->GetAcceptExSockaddrs;

                    DWORD bytes = 0;
                    BOOL result = configuration->AcceptEx(*context->Descriptor, *context->RemoteSocket, context->Buffer.buf,
                        0, context->Buffer.len / 2, context->Buffer.len / 2, &bytes, &context->Overlapped);
                    int lastErrorCode = 0;
                    bool completedSynchronously = result || (lastErrorCode = WSAGetLastError()) != ERROR_IO_PENDING;
                    bool success = result || lastErrorCode == ERROR_IO_PENDING;

                    context->CompletedSynchronously = completedSynchronously;
                    context->CompletedSuccessfully = success;
                    context->ErrorCode = lastErrorCode;

                    if (!success)
                        closesocket(*context->RemoteSocket);
    #elif __linux__
                    context->CompletedSynchronously = false;
                    context->CompletedSuccessfully = false;
                    context->ErrorCode = 0;
                
                    handle->ThreadPool.enqueue_detach(&BeginAcceptOnLinux, handle, context);
    #endif
                }
            }
        }
    }
}
