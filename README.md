# HTTPServer

A multithreaded HTTP/1.1 static file server written in C++ on top of POSIX TCP sockets.
It serves files from `static/`, uses a fixed thread pool for concurrent clients, keeps
recently used files in an LRU cache, and logs each request.

## How it works

```
accept() loop ──► ThreadPool queue ──► worker thread
                                         1. recv() request
                                         2. Parser: method, path, version
                                         3. LRUCache hit? else read from disk and cache it
                                         4. build response (status, Content-Type, Content-Length)
                                         5. send(), Logger, close()
```

| File | What it does |
|---|---|
| `Server` | Opens the socket, then `bind()`, `listen()` (backlog 128) and an `accept()` loop. Hands each client to the thread pool. Returns 200, 404 or 405 (only `GET` is allowed). |
| `ThreadPool` | A fixed set of `std::thread` workers that pull `std::function` tasks from a queue. The queue is guarded by a mutex, and a condition variable wakes the workers. |
| `LRUCache` | A hash map pointing into a doubly linked list. `get`, `put` and eviction are all O(1). A mutex makes it safe to call from any worker. |
| `Parser` | Splits the request line into method, path and HTTP version. |
| `Logger` | Prints `[YYYY-MM-DD HH:MM:SS] METHOD /path STATUS` under a mutex, so lines from different threads don't interleave. |

The server picks `Content-Type` from the file extension: html, css, js, json, pdf, png, jpg
and ico. Any other extension is sent as `text/plain`. Every response sets
`Connection: close`.

## Build and run

The server uses POSIX sockets, so build it on Linux, macOS or WSL. It needs a C++20 compiler
because the code uses `std::string::ends_with`.

```sh
g++ -std=c++20 -O2 -pthread *.cpp -o server
./server
```

Then open <http://localhost:8080/index.html>. By default, `main.cpp` starts the server on
port 8080 with 10 worker threads and a 64-file cache:

```cpp
Server server(8080, 10, 64);   // port, threads, cache entries
```

Run the server from the repo root, because it resolves request paths against `static/`.

## Quick load test

```sh
ab -n 2000 -c 50 http://localhost:8080/index.html     # ApacheBench
```
