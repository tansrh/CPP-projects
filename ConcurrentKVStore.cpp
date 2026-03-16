// ConcurrentKVStore.cpp
// Multithreaded, thread-safe in-memory key-value store

#include <iostream>
#include <unordered_map>
#include <string>
#include <mutex>
#include <thread>
#include <vector>
#include <chrono>
#include <shared_mutex>
template<typename K, typename V>
class ConcurrentKVStore {
    std::unordered_map<K, V> store;
    std::shared_mutex mtx;
public:
    void set(const K& key, const V& value) {
        std::unique_lock<std::shared_mutex> lock(mtx);
        store[key] = value;
    }
    bool get(const K& key, V& value) {
        std::shared_lock<std::shared_mutex> lock(mtx);
        auto it = store.find(key);
        if (it != store.end()) {
            value = it->second;
            return true;
        }
        return false;
    }
    bool erase(const K& key) {
        std::unique_lock<std::shared_mutex> lock(mtx);
        return store.erase(key) > 0;
    }
    void printAll() {
        std::shared_lock<std::shared_mutex> lock(mtx);
        std::cout << "Current store contents:\n";
        for (const auto& kv : store) {
            std::cout << kv.first << ": " << kv.second << std::endl;
        }
    }
};

void threadSet(ConcurrentKVStore<int, double>& kv, int tid) {
    for (int i = 0; i < 5; ++i) {
        kv.set(tid * 10 + i, i * 1.5);
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
}

void threadGet(ConcurrentKVStore<int, double>& kv, int tid) {
    for (int i = 0; i < 5; ++i) {
        double value;
        if (kv.get(tid * 10 + i, value)) {
            std::cout << "Thread " << tid << " got: " << value << std::endl;
        } else {
            std::cout << "Thread " << tid << " could not find key" << std::endl;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(30));
    }
}

int main() {
    ConcurrentKVStore<int, double> kv;
    std::vector<std::thread> threads;
    // Launch threads to set values
    for (int i = 0; i < 3; ++i) {
        threads.emplace_back(threadSet, std::ref(kv), i);
    }
    for (auto& t : threads) t.join();
    kv.printAll();
    // Launch threads to get values
    threads.clear();
    for (int i = 0; i < 3; ++i) {
        threads.emplace_back(threadGet, std::ref(kv), i);
    }
    for (auto& t : threads) t.join();
    kv.erase(11); // Example erase
    kv.printAll();
    return 0;
}
