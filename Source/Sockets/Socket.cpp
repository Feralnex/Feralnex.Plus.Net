#include "../../Headers/IOHandle.h"

#ifdef __linux__
#include <fcntl.h>
#include <arpa/inet.h>
#endif
#include <Headers/Macros.h>

#include "../../Headers/Configuration.h"

namespace Feralnex
{
    namespace Plus
    {
        namespace Net
        {
    #ifdef _WIN32
            template<typename T>
            bool TryLoadExtension(Socket socket, const GUID &guid, T &outFunc)
            {
                DWORD bytes = 0;
                return WSAIoctl(socket, SIO_GET_EXTENSION_FUNCTION_POINTER, (LPVOID)&guid,
                    sizeof(guid), &outFunc, sizeof(outFunc), &bytes, nullptr, nullptr) == 0;
            }
    #endif

            extern "C"
            {
                EXPORT int GetDescriptorSize()
                {
                    return sizeof(Socket);
                }
            
                EXPORT int TryWSAStartup(int *errorCode)
                {
    #ifdef _WIN32
                    WSADATA wsaData;
                    int returnValue = WSAStartup(MAKEWORD(2, 2), &wsaData);
                    bool success = returnValue != SOCKET_ERROR;
                
                    if (!success)
                        *errorCode = WSAGetLastError();

                    return success;
    #elif __linux__
                    return true;
    #endif
                }

                EXPORT bool TryWSACleanup(int *errorCode)
                {
    #ifdef _WIN32
                    int returnValue = WSACleanup();
                    bool success = returnValue != SOCKET_ERROR;

                    if (!success)
                        *errorCode = WSAGetLastError();

                    return success;
    #elif __linux__
                    return true;
    #endif
                }

                EXPORT bool TryCreateSocket(Configuration *configuration, Socket *descriptor, int *errorCode)
                {
    #ifdef _WIN32
                    *descriptor = WSASocket(configuration->AddressFamily, configuration->SocketType, configuration->Protocol, nullptr, 0, WSA_FLAG_OVERLAPPED);

                    bool success = *descriptor != INVALID_SOCKET;
                
                    if (success)
                    {
                        // First try with shared lock (read-only)
                        {
                            std::shared_lock lock(configuration->Lock);

                            if (configuration->AcceptEx != nullptr)
                                return true;
                        }
                        // Not found, need to insert -> exclusive lock
                        {
                            std::unique_lock lock(configuration->Lock);

                            // Double-check in case another thread inserted meanwhile
                            if (configuration->AcceptEx == nullptr)
                            {
                                success = TryLoadExtension(*descriptor, WSAID_ACCEPTEX, configuration->AcceptEx)
                                    && TryLoadExtension(*descriptor, WSAID_GETACCEPTEXSOCKADDRS, configuration->GetAcceptExSockaddrs)
                                    && TryLoadExtension(*descriptor, WSAID_CONNECTEX, configuration->ConnectEx)
                                    && TryLoadExtension(*descriptor, WSAID_DISCONNECTEX, configuration->DisconnectEx);

                                if (!success)
                                {
                                    *errorCode = WSAGetLastError();

                                    closesocket(*descriptor);
                                }
                            }
                        }
                    }
                    else
                    {
                        *errorCode = WSAGetLastError();
                    }
    #elif __linux__
                    *descriptor = socket(configuration->AddressFamily, configuration->SocketType, configuration->Protocol);

                    bool success = *descriptor != -1;

                    if (!success)
                        *errorCode = errno;
    #endif

                    return success;
                }

                EXPORT bool TryPrepareSocketForAsync(Socket* socket, IOHandle handle, int* errorCode)
                {
    #ifdef _WIN32
                    IOHandle result = CreateIoCompletionPort((HANDLE)*socket, handle, (ULONG_PTR)*socket, 0);
                    bool success = result != NULL;

                    if (!success)
                        *errorCode = GetLastError();

                    return success;
    #elif __linux__
                    return true;
    #endif
                }

                EXPORT bool TryBindSocket(Socket *descriptor, sockaddr *endPoint, SocketLength size, int *errorCode)
                {
                    int returnValue = bind(*descriptor, endPoint, size);
    #ifdef _WIN32
                    bool success = returnValue != SOCKET_ERROR;

                    if (!success)
                        *errorCode = WSAGetLastError();
                    else
    #elif __linux__
                    bool success = returnValue != -1;

                    if (!success)
                        *errorCode = errno;
                    else
    #endif
                        getsockname(*descriptor, endPoint, &size);

                    return success;
                }

                EXPORT bool TryCloseSocket(Socket *descriptor, int *errorCode)
                {
    #ifdef _WIN32
                    int returnValue = closesocket(*descriptor);
                    bool success = returnValue != SOCKET_ERROR;

                    if (!success)
                        *errorCode = WSAGetLastError();
    #elif __linux__
                    int returnValue = close(*descriptor);
                    bool success = returnValue != -1;

                    if (!success)
                        *errorCode = errno;
    #endif

                    return success;
                }

                EXPORT bool TryGetSocketOption(Socket *descriptor, int layer, int option, Byte *value, SocketLength *valueLength, int *errorCode)
                {
                    int returnValue = getsockopt(*descriptor, layer, option, value, valueLength);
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

                EXPORT bool TrySetSocketOption(Socket *descriptor, int layer, int option, Byte *value, SocketLength valueLength, int *errorCode)
                {
                    int returnValue = setsockopt(*descriptor, layer, option, value, valueLength);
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
            }
        }
    }
}
