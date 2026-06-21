#pragma once

#include "../Types.h"
#include "SocketContext.h"

namespace Feralnex
{
    namespace Plus
    {
        namespace Net
        {
            struct SocketContexts
            {
                SocketContext **Contexts;
                int Length;
                int EventCount;

                SocketContexts(int length)
                {
                    Contexts = new SocketContext*[length];
                    Length = length;
                    EventCount = 0;
                }

                ~SocketContexts()
                {
                    delete[] Contexts;
                }
            };
        }
    }
}