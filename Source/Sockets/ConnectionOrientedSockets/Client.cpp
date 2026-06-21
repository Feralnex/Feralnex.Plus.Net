#ifdef __linux__
#include <errno.h>
#endif
#include <Headers/Macros.h>

#include "../../../Headers/IOHandle.h"
#include "../../../Headers/Configuration.h"
#include "../../../Headers/Contexts/ConnectContext.h"
#include "../../../Headers/Contexts/ClientContext.h"

namespace Feralnex
{
    namespace Plus
    {
        namespace Net
        {
            extern "C"
            {
                EXPORT bool TryConnect(Socket *descriptor, const sockaddr *endPoint, SocketLength endPointSize, int *errorCode)
                {
                    int returnValue = connect(*descriptor, endPoint, endPointSize);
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

    #ifdef __linux__
                void BeginConnectOnLinux(IOHandle handle, ConnectContext *context)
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

                    io_uring_prep_connect(sqe, *context->Descriptor, context->EndPoint, context->EndPointLength);
                    io_uring_sqe_set_data(sqe, context);
                    io_uring_submit(ring);

                    handle->SubmissionQueue.enqueue(ring);
                }
    #endif

                EXPORT void BeginConnect(IOHandle handle, Configuration *configuration, ConnectContext *context)
                {
    #ifdef _WIN32
                    DWORD bytes = 0;
                    BOOL result = configuration->ConnectEx(*context->Descriptor, context->EndPoint,
                        context->EndPointLength, NULL, 0, NULL, &context->Overlapped);
                    int lastErrorCode = 0;
                    bool completedSynchronously = result || (lastErrorCode = WSAGetLastError()) != ERROR_IO_PENDING;
                    bool success = result || lastErrorCode == ERROR_IO_PENDING;

                    context->CompletedSynchronously = completedSynchronously;
                    context->CompletedSuccessfully = success;
                    context->ErrorCode = lastErrorCode;
    #elif __linux__
                    context->CompletedSynchronously = false;
                    context->CompletedSuccessfully = false;
                    context->ErrorCode = 0;
                
                    handle->ThreadPool.enqueue_detach(&BeginConnectOnLinux, handle, context);
    #endif
                }

                EXPORT bool TryShutdown(Socket *descriptor, int *errorCode)
                {
    #ifdef _WIN32
                    int code = SD_SEND;
    #elif __linux__
                    int code = SHUT_WR;
    #endif
                    int returnValue = shutdown(*descriptor, code);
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

    #ifdef __linux__
                void BeginShutdownOnLinux(IOHandle handle, SocketContext *context)
                {
                    int code = SHUT_RDWR;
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

                    io_uring_prep_shutdown(sqe, *context->Descriptor, code);
                    io_uring_sqe_set_data(sqe, context);
                    io_uring_submit(ring);

                    handle->SubmissionQueue.enqueue(ring);
                }
    #endif

                EXPORT void BeginShutdown(IOHandle handle, Configuration *configuration, SocketContext *context)
                {
    #ifdef _WIN32
                    DWORD bytes = 0;
                    BOOL result = configuration->DisconnectEx(*context->Descriptor, &context->Overlapped, 0, 0);
                    int lastErrorCode = 0;
                    bool completedSynchronously = result || (lastErrorCode = WSAGetLastError()) != ERROR_IO_PENDING;
                    bool success = result || lastErrorCode == ERROR_IO_PENDING;

                    context->CompletedSynchronously = completedSynchronously;
                    context->CompletedSuccessfully = success;
                    context->ErrorCode = lastErrorCode;
    #elif __linux__
                    context->CompletedSynchronously = false;
                    context->CompletedSuccessfully = false;
                    context->ErrorCode = 0;
                
                    handle->ThreadPool.enqueue_detach(&BeginShutdownOnLinux, handle, context);
    #endif
                }

                EXPORT bool TryReceive(Socket *descriptor, Byte *buffer, Size length, int flags, SignedSize *bytesReceived, int *errorCode)
                {
                    *bytesReceived = recv(*descriptor, buffer, length, flags);

    #ifdef _WIN32
                    bool success = *bytesReceived != SOCKET_ERROR;

                    if (!success)
                        *errorCode = WSAGetLastError();
    #elif __linux__
                    bool success = *bytesReceived != -1;

                    if (!success)
                        *errorCode = errno;
    #endif

                    return success;
                }

    #ifdef __linux__
                void BeginReceiveOnLinux(IOHandle handle, ClientContext *context)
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
                
                    io_uring_prep_recv(sqe, *context->Descriptor, context->Buffer.iov_base, context->Buffer.iov_len, context->Flags);
                    io_uring_sqe_set_data(sqe, context);
                    io_uring_submit(ring);

                    handle->SubmissionQueue.enqueue(ring);
                }
    #endif

                EXPORT void BeginReceive(IOHandle handle, ClientContext *context)
                {
    #ifdef _WIN32
                    int result = WSARecv(*context->Descriptor, &context->Buffer, 1,
                        &context->BytesTransferred, &context->Flags, &context->Overlapped, nullptr);
                    int lastErrorCode = 0;
                    bool completedSynchronously = result == 0 || (lastErrorCode = WSAGetLastError()) != ERROR_IO_PENDING;
                    bool success = result != SOCKET_ERROR || lastErrorCode == WSA_IO_PENDING;

                    context->CompletedSynchronously = completedSynchronously;
                    context->CompletedSuccessfully = success;
                    context->ErrorCode = lastErrorCode;
    #elif __linux__
                    context->CompletedSynchronously = false;
                    context->CompletedSuccessfully = false;
                    context->ErrorCode = 0;
                
                    handle->ThreadPool.enqueue_detach(&BeginReceiveOnLinux, handle, context);
    #endif
                }

                EXPORT bool TrySend(Socket *descriptor, const Byte *buffer, Size length, int flags, SignedSize *bytesSent, int *errorCode)
                {
                    *bytesSent = send(*descriptor, buffer, length, flags);

    #ifdef _WIN32
                    bool success = *bytesSent != SOCKET_ERROR;

                    if (!success)
                        *errorCode = WSAGetLastError();
    #elif __linux__
                    bool success = *bytesSent != -1;

                    if (!success)
                        *errorCode = errno;
    #endif

                    return success;
                }

    #ifdef __linux__
                void BeginSendOnLinux(IOHandle handle, ClientContext *context)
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

                    io_uring_prep_send(sqe, *context->Descriptor, context->Buffer.iov_base, context->Buffer.iov_len, context->Flags);
                    io_uring_sqe_set_data(sqe, context);
                    io_uring_submit(ring);

                    handle->SubmissionQueue.enqueue(ring);
                }
    #endif

                EXPORT void BeginSend(IOHandle handle, ClientContext *context)
                {
    #ifdef _WIN32
                    int result = WSASend(*context->Descriptor, &context->Buffer, 1,
                        &context->BytesTransferred, context->Flags, &context->Overlapped, nullptr);
                    int lastErrorCode = 0;
                    bool completedSynchronously = result == 0 || (lastErrorCode = WSAGetLastError()) != ERROR_IO_PENDING;
                    bool success = result != SOCKET_ERROR || lastErrorCode == WSA_IO_PENDING;

                    context->CompletedSynchronously = completedSynchronously;
                    context->CompletedSuccessfully = success;
                    context->ErrorCode = lastErrorCode;
    #elif __linux__
                    context->CompletedSynchronously = false;
                    context->CompletedSuccessfully = false;
                    context->ErrorCode = 0;
                
                    handle->ThreadPool.enqueue_detach(&BeginSendOnLinux, handle, context);
    #endif
                }
            }
        }
    }
}
