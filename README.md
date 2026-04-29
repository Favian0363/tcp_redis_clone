# Toy Redis

A minimalist C++ implementation of a Redis-style key-value store. This project focuses on low-level systems programming and the mechanics of high-throughput networking.

## Project Scope
This is a toy clone. It serves as a playground for C++ concurrency and protocol design. The goal is to build a fast, reliable server from the ground up without heavy external libraries.

## Current Progress
The core networking layer is operational. It handles concurrent traffic and understands basic protocol structures.

* **Multithreaded TCP Server**: Uses a thread-per-connection model to manage multiple clients simultaneously.
* **RESP Parser**: Initial implementation of the Redis Serialization Protocol. It processes incoming byte streams into actionable commands.

## Getting Started
The project uses standard C++ features. You will need a compiler that supports C++20.

### Build
Run the following command in your terminal to compile the source.
```bash
g++ -std=c++20 src/*.cpp -o toy-redis -lpthread
```

### Run
Start the server on the default port.
```bash
./toy-redis
```

## Future Work
* Implement a thread-safe hash map for data storage.
* Add support for basic commands like `GET`, `SET`, and `DEL`.
* Build a simple disk persistence layer to save data between restarts.
* Integrate an event-driven loop for better scaling.

The server currently uses `std::thread` for worker management. Initial benchmarks show stable connection handling under local stress tests.
