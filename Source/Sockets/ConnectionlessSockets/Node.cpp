#include <Headers/Macros.h>

#include "../../../Headers/IOHandle.h"
#include "../../../Headers/Contexts/NodeContext.h"

namespace Feralnex
{
    namespace Plus
    {
        namespace Net
        {
            extern "C"
            {
                EXPORT bool TryReceiveFrom(Socket *descriptor, Byte *buffer, Size length, int flags, sockaddr *endPoint, SocketLength endPointSize, SignedSize *bytesReceived, int *errorCode)
                {
                    *bytesReceived = recvfrom(*descriptor, buffer, length, flags, endPoint, &endPointSize);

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
                void BeginReceiveFromOnLinux(IOHandle handle, NodeContext *context)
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

                    io_uring_prep_recvmsg(sqe, *context->Descriptor, &context->MessageHeader, 0);
                    io_uring_sqe_set_data(sqe, context);
                    io_uring_submit(ring);

                    handle->SubmissionQueue.enqueue(ring);
                }
    #endif

                EXPORT void BeginReceiveFrom(IOHandle handle, NodeContext *context)
                {
    #ifdef _WIN32
                    int result = WSARecvFrom(*context->Descriptor, &context->Buffer, 1, &context->BytesTransferred, &context->Flags,
                        context->EndPoint, &context->EndPointLength, &context->Overlapped, nullptr);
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
                
                    handle->ThreadPool.enqueue_detach(&BeginReceiveFromOnLinux, handle, context);
    #endif
                }

                EXPORT bool TrySendTo(Socket *descriptor, const Byte *buffer, Size length, int flags, sockaddr *endPoint, SocketLength endPointSize, SignedSize *bytesSent, int *errorCode)
                {
                    *bytesSent = sendto(*descriptor, buffer, length, flags, endPoint, endPointSize);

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
                void BeginSendToOnLinux(IOHandle handle, NodeContext *context)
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

                    io_uring_prep_sendmsg(sqe, *context->Descriptor, &context->MessageHeader, context->Flags);
                    io_uring_sqe_set_data(sqe, context);
                    io_uring_submit(ring);

                    handle->SubmissionQueue.enqueue(ring);
                }
    #endif

                EXPORT void BeginSendTo(IOHandle handle, NodeContext *context)
                {
    #ifdef _WIN32
                    int result = WSASendTo(*context->Descriptor, &context->Buffer, 1, &context->BytesTransferred, context->Flags,
                        context->EndPoint, context->EndPointLength, &context->Overlapped, nullptr);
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
                
                    handle->ThreadPool.enqueue_detach(&BeginSendToOnLinux, handle, context);
    #endif
                }
            }
        }
    }
}
