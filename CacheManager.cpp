#include "CacheManager.h"
#include "auditlog.h" 
#include <iostream>

CacheObject* CacheManager::get_item(const std::string& key) {
    std::shared_lock<std::shared_mutex> read_lock(cache_mutex_);
    auto it = cache_map_.find(key);
    if (it != cache_map_.end()) {
        it->second->access_count++;
        return it->second; 
    }
    return nullptr;
}

void CacheManager::evict_item(const std::string& key) {
    std::shared_lock<std::shared_mutex> read_lock(cache_mutex_);
    auto it = cache_map_.find(key);
    
    if (it != cache_map_.end()) {
        read_lock.unlock(); 
        
        std::unique_lock<std::shared_mutex> write_lock(cache_mutex_);
        
        CacheObject* obj = it->second;
        cache_map_.erase(it);
        
        AuditLogger::log_eviction(key); 
        
        delete obj; 
    }
}
