#include "../../Headers/IOHandle.h"

#ifdef __linux__
#include <cstring>
#include <cstdint>
#include <cstdlib>
#include <thread>
#endif
#include <type_traits>
#include <Headers/Macros.h>

#include "../../Headers/Contexts/SocketContext.h"
#include "../../Headers/Contexts/SocketContexts.h"

namespace Feralnex
{
    namespace Plus
    {
        namespace Net
        {
            extern "C"
            {
                EXPORT bool TryCreateHandle(void** handle, uint32_t numberOfThreads, int* errorCode)
                {
    #ifdef _WIN32
                    *handle = CreateIoCompletionPort(INVALID_HANDLE_VALUE, NULL, 0, numberOfThreads);

                    bool success = handle != NULL;

                    if (!success)
                        *errorCode = GetLastError();

                    return success;
    #elif __linux__
                    if (numberOfThreads <= 0)
                        numberOfThreads = static_cast<int>(std::thread::hardware_concurrency());
                
                    struct io_uring** rings = new struct io_uring*[numberOfThreads];

                    struct io_uring_params params = {0};
                    unsigned primaryFlags = IORING_SETUP_SQPOLL | IORING_SETUP_SINGLE_ISSUER;
                    params.flags = primaryFlags;
                    params.sq_entries = 4096;
                    params.cq_entries = params.sq_entries * 2;

                    rings[0] = new io_uring();
                    int result = io_uring_queue_init_params(4096, rings[0], &params);
                    bool success = result == 0;
                
                    if (!success) {
                        *errorCode = -result;

                        return success;
                    }

                    struct io_uring_params secondaryParams = {0};
                    unsigned sec_flags = IORING_SETUP_SQPOLL | IORING_SETUP_ATTACH_WQ | IORING_SETUP_SINGLE_ISSUER;
                    secondaryParams.flags = sec_flags;
                    secondaryParams.wq_fd = rings[0]->ring_fd;
                    secondaryParams.sq_entries = 4096;
                    secondaryParams.cq_entries = secondaryParams.sq_entries * 2;

                    for (int index = 1; index < numberOfThreads; index++)
                    {
                        io_uring* ring = new io_uring();
                        rings[index] = ring;
                        result = io_uring_queue_init_params(4096, ring, &secondaryParams);
                        success = result == 0;

                        if (!success)
                        {
                            *errorCode = -result;

                            delete ring;

                            return success;
                        }
                    }

                    if (success)
                        *handle = new HANDLE(rings, numberOfThreads);

                    return success;
    #endif
                }

                EXPORT void DisposeHandle(IOHandle handle)
                {
    #ifdef _WIN32
                    CloseHandle(handle);
    #elif __linux__
                    delete handle;
    #endif
                }

                EXPORT Entries AllocateEntries(int count)
                {
                    return new Entry[count];
                }

                EXPORT void FreeEntries(Entries entries)
                {
                    delete[] entries;
                }

                EXPORT bool TryHandleCompletions(IOHandle handle, Entries entries, SocketContexts *contexts, int count, int *errorCode)
                {
    #ifdef _WIN32
                    unsigned long completionEventCount = 0;
                    bool success = GetQueuedCompletionStatusEx(handle, entries, count, &completionEventCount, INFINITE, FALSE);

                    if (success)
                    {
                        contexts->EventCount = (int)completionEventCount;

                        for (ULONG index = 0; index < completionEventCount; index++)
                        {
                            Entry* entry = &entries[index];
                            OVERLAPPED *overlapped = entry->lpOverlapped;
                            SocketContext *context = CONTAINING_RECORD(overlapped, SocketContext, Overlapped);

                            contexts->Contexts[index] = context;
                            context->HandleCompletionEvent(entry);
                        }

                        std::memset(entries, 0, sizeof(OVERLAPPED_ENTRY) * completionEventCount);
                    }
                    else
                    {
                        *errorCode = GetLastError();
                    }
    #elif __linux__
                    io_uring* ring;
                    handle->CompletionQueue.wait_dequeue(ring);
                    io_uring_cqe *entry;
                    int result = io_uring_wait_cqe(ring, &entry);
                    bool success = result == 0;

                    if (success)
                    {
                        contexts->EventCount = io_uring_peek_batch_cqe(ring, entries, count);

                        for (unsigned index = 0; index < contexts->EventCount; index++)
                        {
                            entry = entries[index];
                            SocketContext *context = static_cast<SocketContext*>(io_uring_cqe_get_data(entry));

                            contexts->Contexts[index] = context;
                            context->HandleCompletionEvent(&entry);
                        }

                        io_uring_cq_advance(ring, contexts->EventCount);
                    }
                    else
                    {
                        *errorCode = -result;
                    }

                    handle->CompletionQueue.enqueue(ring);
    #endif

                    return success;
                }
            }
        }
    }
}
