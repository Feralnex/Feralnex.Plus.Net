# About

A lightweight C# interop library for custom native socket APIs. Exposes socket operations as `extern "C"` functions callable from managed code via P/Invoke. Leverages the **[Feralnex.Plus](https://github.com/Feralnex/Feralnex.Plus)** library for macros and unified types.

## Build

| Platform | Dependencies |
|----------|-------------|
| Windows  | [Feralnex.Plus](https://github.com/Feralnex/Feralnex.Plus) (auto-fetched) |
| Linux    | Feralnex.Plus + [liburing](https://github.com/axboe/liburing) + [concurrentqueue](https://github.com/cameron314/concurrentqueue) + [thread-pool](https://github.com/DeveloperPaul123/thread-pool) (all auto-fetched) |

```sh
cmake -B build       # configure (C++20, shared lib)
cmake --build build  # build
```

Cross-platform via `#ifdef _WIN32` / `#elif __linux__` — Windows uses IOCP + Winsock, Linux uses io_uring.

## Layout

### Headers/

| File | Purpose |
|------|---------|
| `Types.h` | Cross-platform socket type aliases (`Socket`, `SocketLength`, `Entry`) |
| `IOHandle.h` | Unified I/O handle — Windows `HANDLE` alias; Linux `struct Handle` wrapping io_uring rings + thread pool |
| `Configuration.h` | Socket setup params: AddressFamily, SocketType, Protocol + Win32 extension function pointers |
| `SocketContext.h` | Base context struct with virtual `HandleCompletionEvent`, used in IOCP (OVERLAPPED) and io_uring |
| `ClientContext.h` | Context for async send/receive (inherits SocketContext) |
| `ConnectContext.h` | Context for async connect (inherits SocketContext) |
| `AcceptContext.h` | Context for async accept (inherits SocketContext) |
| `NodeContext.h` | Context for connectionless async send/receive (inherits SocketContext) |
| `SocketContexts.h` | Bulk holder for multiple SocketContext instances |

### Source/

Source files are organized by category, each exposing `extern "C"` functions with the `EXPORT` macro for C# interop.

| Path | What it exposes |
|------|----------------|
| `Contexts/` (6 files) | `New`/`Delete`/`GetXxxOffset` helpers for each context struct |
| `EndPoints/` (3 files) | `sockaddr`/`sockaddr_in`/`sockaddr_in6` size, field offsets, and `inet_pton`-based address parsing |
| `Options/` (4 files) | Socket/TCP/IPv4/IPv6 option constant getters (`SO_KEEPALIVE`, `TCP_NODELAY`, etc.) |
| `Sockets/ConnectionOrientedSockets/Client.cpp` | Connect, shutdown, send, receive — blocking + non-blocking variants |
| `Sockets/ConnectionOrientedSockets/Listener.cpp` | Listen, accept — blocking + non-blocking |
| `Sockets/ConnectionlessSockets/Node.cpp` | Datagram send/receive — blocking + non-blocking |
| `Sockets/Socket.cpp` | Socket lifecycle (create, close, bind), WSAStartup/WSACleanup, IOCP association |
| `Sockets/IOHandle.cpp` | IOHandle heap alloc/dealloc, completion entry management |
| `AddressFamily.cpp` | `AF_UNSPEC` / `AF_INET` / `AF_INET6` constant getters |
| `Configuration.cpp` | Configuration struct alloc + field offsets |
| `ProtocolType.cpp` | Protocol constant getters (`IPPROTO_TCP`, `IPPROTO_UDP`, etc.) |
| `SocketError.cpp` | Cross-platform error constant getters (`WSAENOTCONN` / `ENOTCONN`) |
| `SocketType.cpp` | Socket type constant getters (`SOCK_STREAM`, `SOCK_DGRAM`, etc.) |

## Conventions

- Every public function is `extern "C"` with `EXPORT` macro from the Feralnex.Plus library
- `TryXxx` functions return `bool` with out `int* errorCode`
- All code lives in `namespace Feralnex::Plus::Net`
- Linux-only dependencies (`liburing`, `concurrentqueue`, `thread-pool`) are guarded by `FetchContent` in CMake — Windows builds skip them
- No test suite exists
