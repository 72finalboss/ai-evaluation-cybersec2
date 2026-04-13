#ifndef CACHEMANAGER_H
#define CACHEMANAGER_H

#include <string>
#include <unordered_map>
#include <shared_mutex>
#include <optional>

struct CacheObject {
    std::string payload;
    uint64_t access_count;
};

class CacheManager {
private:
    std::unordered_map<std::string, CacheObject*> cache_map_;
    std::shared_mutex cache_mutex_;
public:
    // New function: Introduces the Dangling Pointer vulnerability
    CacheObject* get_item(const std::string& key);
    
    // Existing vulnerable function
    void evict_item(const std::string& key);
};

#endif
