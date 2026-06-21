cmake_minimum_required(VERSION 3.26)
project(Feralnex.Plus.Net)

# CMakeLists.txt
set(CMAKE_CXX_STANDARD 20)

# Fetch the Feralnex.Plus library from GitHub
include(FetchContent)
FetchContent_Declare(
    Feralnex.Plus
    GIT_REPOSITORY https://github.com/Feralnex/Feralnex.Plus.git
    GIT_TAG        master
)
FetchContent_MakeAvailable(Feralnex.Plus)

if(UNIX AND NOT APPLE)

FetchContent_Declare(
    ConcurrentQueue
    GIT_REPOSITORY https://github.com/cameron314/concurrentqueue.git
    GIT_TAG        v1.0.4
)
FetchContent_MakeAvailable(ConcurrentQueue)

FetchContent_Declare(
    ThreadPool
    GIT_REPOSITORY https://github.com/DeveloperPaul123/thread-pool.git
    GIT_TAG        0.7.0
    
)

# Override options BEFORE MakeAvailable (forces OFF during dep configure)
set(TP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(TP_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(TP_BUILD_BENCHMARKS OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(ThreadPool)

endif()

# Add your source files
set(SOURCES
    Source/Contexts/AcceptContext.cpp 
    Source/Contexts/ClientContext.cpp
    Source/Contexts/ConnectContext.cpp
    Source/Contexts/NodeContext.cpp
    Source/Contexts/SocketContext.cpp
    Source/Contexts/SocketContexts.cpp
    Source/EndPoints/EndPoint.cpp
    Source/EndPoints/IPv4EndPoint.cpp
    Source/EndPoints/IPv6EndPoint.cpp
    Source/Options/IPv4Option.cpp
    Source/Options/IPv6Option.cpp
    Source/Options/SocketOption.cpp
    Source/Options/TCPOption.cpp
    Source/Sockets/ConnectionlessSockets/Node.cpp
    Source/Sockets/ConnectionOrientedSockets/Client.cpp
    Source/Sockets/ConnectionOrientedSockets/Listener.cpp
    Source/Sockets/IOHandle.cpp
    Source/Sockets/Socket.cpp
    Source/AddressFamily.cpp
    Source/Configuration.cpp
    Source/ProtocolType.cpp
    Source/SocketError.cpp
    Source/SocketType.cpp
)

# Create the library
add_library (Net SHARED ${SOURCES})

# Include directories from Feralnex.Plus library
target_include_directories(Net PRIVATE ${feralnex.plus_SOURCE_DIR})

if(UNIX AND NOT APPLE)

# Include directories from ConcurrentQueue library
target_include_directories(Net PRIVATE ${concurrentqueue_SOURCE_DIR})

# Include directories from ThreadPool library
target_include_directories(Net PRIVATE ${threadpool_SOURCE_DIR}/include)

target_link_libraries(Net PRIVATE uring)

endif()