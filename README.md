# STL Redis Cache

## 📘 Overview

This is a lightweight distributed cache management tool designed to optimize data access efficiency by combining in-memory LRU caching with Redis-based distributed synchronization.
It helps applications quickly serve user requests from local memory while keeping data consistent across multiple nodes via Redis.

## 🚀 Features
🧠 Local In-Memory Cache (LRU)

Implements an LRU (Least Recently Used) cache using std::list and std::map.

Automatically evicts the least-used data when capacity is reached.

Uses smart pointers to ensure safe and leak-free resource management.

🌐 Distributed Synchronization

Synchronizes local cache updates to Redis, ensuring all nodes share a consistent global cache.

Supports conditional synchronization to reduce redundant writes.

⚙️ Scalable Design

Multiple local cache nodes can coexist and share the same Redis backend.

Can be extended to use Redis Pub/Sub for cache invalidation or real-time update notifications.

## 💡 Key Technologies

C++ OOP design for clean class abstraction and modularity.

STL containers: std::map for key-value mapping, std::list for LRU order tracking.

Smart pointers (std::shared_ptr) for robust memory management.

Redis integration via mock or real Redis clients (e.g., hiredis, cpp_redis).

🧩 Architecture
+-------------------+       +-------------------+
|   Node A (LRU)    | <-->  |   Node B (LRU)    |
+-------------------+       +-------------------+
        |                          |
        +------------+-------------+
                     |
               [ Redis Backend ]
             Global Distributed Cache

## 🧪 Example Use Case

Local applications read/write data to their LRU cache.

When data changes, updates are pushed to Redis.

Other nodes can subscribe to Redis updates (Pub/Sub) to stay synchronized.

🔧 Future Improvements

Integrate with real Redis clients.

Implement Pub/Sub-based invalidation.

Add multi-threaded cache management and monitoring APIs.

## 🛠️ Build Instructions

### Prerequisites

- A C++ compiler that supports C++17 (e.g., g++)

### To build:

```bash
g++ -std=c++17 -o main main.cpp -pthread
```

### To run:
```bash
./main
```

## 📄 License

This project is for educational purposes. Feel free to use and modify as needed.

---

**Author**: Yoyo Chang  
**Last Updated**: September 2025  
**C++ Standard**: C++17