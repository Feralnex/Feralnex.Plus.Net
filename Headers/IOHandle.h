#pragma once

#ifdef _WIN32
#include <winsock2.h>
#pragma comment(lib, "Ws2_32.lib")
#elif __linux__
#include <blockingconcurrentqueue.h>
#include <liburing.h>
#include <thread_pool/thread_pool.h>

#include "Contexts/SocketContext.h"
#endif

namespace Feralnex
{
    namespace Plus
    {
        namespace Net
        {
#ifdef _WIN32
            typedef HANDLE IOHandle;
#elif __linux__
            typedef struct HANDLE
            {
            private:
                struct io_uring** Rings;
                
            public:
                std::size_t Count;
                dp::thread_pool<> ThreadPool;
                moodycamel::BlockingConcurrentQueue<io_uring*> SubmissionQueue;
                moodycamel::BlockingConcurrentQueue<io_uring*> CompletionQueue;

                HANDLE(io_uring** rings, int count) : ThreadPool(count)
                {
                    Rings = rings;
                    Count = count;

                    for (std::size_t index = 0; index < Count; index++)
                    {
                        SubmissionQueue.enqueue(Rings[index]);
                        CompletionQueue.enqueue(Rings[index]);
                    }
                }

                ~HANDLE()
                {
                    for (int index = 0; index < Count; index++)
                    {
                        io_uring* ring = Rings[index];
                        if (ring != nullptr)
                        {
                            io_uring_queue_exit(ring);

                            delete ring;
                        }
                    }

                    delete[] Rings;
                }
            } *IOHandle;
#endif
        }
    }
}