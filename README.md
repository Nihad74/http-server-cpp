# C++ HTTP Server

A small HTTP server I built as a learning project for systems programming in C++20. It follows an HTTP request from a POSIX TCP socket through parsing, request handling, and response serialization.

## What I explored

- TCP connections with POSIX sockets and a move-only RAII wrapper for file descriptors.
- Incremental HTTP header parsing and static file responses for HTML and PNG files.
- A worker pool with a shared queue, a mutex, and a condition variable.
- I/O multiplexing with `poll()` and non-blocking reads. The main thread collects request headers and hands complete requests to a worker.

## Build and run

Use a C++20 compiler and CMake 3.20 or newer in a POSIX environment such as Linux or WSL.

```sh
git clone https://github.com/Nihad74/http-server-cpp.git
cd http-server-cpp
cmake -S . -B build
cmake --build build
./build/http_server_cpp
```

The server listens on `127.0.0.1:8089` for local experiments. Run it from the repository root so it can find the static files in `www/`.

```sh
curl -i http://127.0.0.1:8089/health
curl -i http://127.0.0.1:8089/index.html
```
