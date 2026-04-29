# In-Memory Key-Value Store with TTL (C++)

A thread-safe, Redis-like in-memory key-value store supporting TTL-based expiration, persistence, and pattern-based key lookup.

---

## 🚀 Features

- ✅ SET, GET, DEL operations
- ⏱️ TTL support (EX seconds)
- 🔄 Lazy expiration + periodic background cleanup
- 🔍 KEYS pattern matching (*, prefix*)
- 💾 Persistence via SAVE / LOAD
- 📊 STATS for memory and usage insights
- 🧵 Thread-safe (mutex-protected shared state)

---

## 🧠 Design Decisions

### 1. Data Structure
- Used unordered_map<string, Entry>
- Provides O(1) average time complexity for operations

### 2. TTL Handling
- Expiry stored as absolute timestamp
- Two strategies used:
  - Lazy expiration → checked during GET/TTL
  - Background cleanup thread → runs every 1 second

👉 This balances performance and memory usage.

---

### 3. Thread Safety
- Used std::mutex with lock_guard
- Ensures safe concurrent access between:
  - Main thread (commands)
  - Cleanup thread

---

### 4. Persistence
- Implemented via simple snapshot file (snapshot.txt)
- Stores:
  - key
  - value
  - expiry timestamp

---

## 📦 Supported Commands

| Command | Description |
|--------|------------|
| SET key value | Store value |
| SET key value EX sec | Store with TTL |
| GET key | Retrieve value |
| DEL key | Delete key |
| TTL key | Remaining time |
| KEYS pattern | Match keys |
| SAVE | Save snapshot |
| LOAD | Load snapshot |
| STATS | Show system stats |

---

## 🧪 Example

bash SET user:1 Alice EX 10 GET user:1 TTL user:1 KEYS user:* SAVE DEL user:1 LOAD GET user:1 

---

## ⚙️ How to Build & Run

bash g++ main.cpp -o app ./app 

Then enter commands line by line.

---

## 📊 Sample Output

txt OK Alice 9 user:1 OK OK Alice 

---

## ⚠️ Limitations

- ❌ Values with spaces are not supported (simplified parser)
- ❌ Pattern matching is limited (only * and prefix*)
- ❌ Snapshot format is not strict JSON (lightweight text format)
- ❌ TTL may have ±1 second variation (expected in real systems)

---

## 🔄 Trade-offs

- Simplicity over full Redis feature parity
- Used mutex instead of advanced lock-free structures
- Skipped TCP networking to prioritize core functionality

---

## 🧠 Future Improvements

- Full glob pattern support
- TCP socket-based client-server model
- LRU eviction policy
- Support for complex data types (lists, counters)

---

## 🎯 Summary

This project demonstrates:
- Efficient in-memory data handling
- Concurrency control
- Expiration strategies
- System design trade-offs

A simplified but practical implementation of a Redis-like