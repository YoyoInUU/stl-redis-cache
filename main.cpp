#include <chrono>
#include <iostream>
#include <list>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <utility>
using namespace std;

class MockRedis {
  private:
    mutex redis_mutex;
    map<string, string> redis_storage;

  public:
    void set(const string& key, const string& value) {
        lock_guard<mutex> lock(redis_mutex);
        redis_storage[key] = value;
        cout << "[Redis] SET: " << key << " -> " << value << endl;
    }

    string get(const string& key) {
        lock_guard<mutex> lock(redis_mutex);
        if (redis_storage.count(key)) {
            cout << "[Redis] GET: " << key << " -> " << redis_storage[key] << endl;
            return redis_storage[key];
        }
        cout << "[Redis] GET: " << key << " -> (not found)" << endl;
        return "";
    }
};

// LRU Cache node (in-memory cache)
class LRUCache {
  private:
    size_t capacity;
    list<pair<string, string>> cache_list;                       // LRU: store key-value pairs
    map<string, list<pair<string, string>>::iterator> cache_map; // Quick lookup
    shared_ptr<MockRedis> redis;                                 // Redis for data synchronization

  public:
    LRUCache(size_t capacity, shared_ptr<MockRedis> redis)
        : capacity(capacity), redis(move(redis)) {}

    // Get data
    string get(const string& key) {
        auto it = cache_map.find(key);
        if (it == cache_map.end()) {
            // Not found in memory, try to get it from Redis
            string value = redis->get(key);
            if (!value.empty()) {
                set(key, value); // Add it to the local cache
            }
            return value;
        } else {
            // Found in cache, move it to the front (LRU logic)
            cache_list.splice(cache_list.begin(), cache_list, it->second);
            return it->second->second;
        }
    }

    // Store data
    void set(const string& key, const string& value) {
        auto it = cache_map.find(key);
        if (it != cache_map.end()) {
            // If already exists, update value and move it to the front
            cache_list.splice(cache_list.begin(), cache_list, it->second);
            it->second->second = value;
        } else {
            // If not exists, insert a new node
            if (cache_list.size() >= capacity) {
                // Remove the least recently used node
                auto last = cache_list.back();
                cache_map.erase(last.first);
                cache_list.pop_back();
            }
            cache_list.emplace_front(key, value); // Insert at the front
            cache_map[key] = cache_list.begin();
        }
        // Sync data to Redis
        redis->set(key, value);
    }
};

// Test code
int main() {
    // Create a MockRedis instance
    auto redis = make_shared<MockRedis>();

    // Create an LRU Cache with capacity 3
    LRUCache cache(3, redis);

    // Insert data
    cache.set("key1", "value1");
    cache.set("key2", "value2");
    cache.set("key3", "value3");

    // Read data
    cout << "Get key1: " << cache.get("key1") << endl;

    // Insert new data, triggering LRU eviction
    cache.set("key4", "value4");

    // Verify whether key2 was evicted
    cout << "Get key2: " << cache.get("key2") << endl;

    // Retrieve evicted key1 from Redis
    cout << "Get key1: " << cache.get("key1") << endl;

    return 0;
}