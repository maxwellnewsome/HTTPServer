#pragma once
#include <string>
#include <mutex>
#include <utility>
#include <list> 
#include <unordered_map>

class LRUCache{
    public:
        LRUCache(size_t cacheSize);
        ~LRUCache();
        bool get(const std::string& key, std::string& fileContents); //return true if found in cache. Also alters outValue with the contents of the file requested (if found)
        void put(const std::string& key, const std::string& fileContents); //insert the file into the cache. Evicts LRU if cache is full 
    private:
        size_t cacheSize;
        std::list<std::pair<std::string, std::string>> fileList;
        std::unordered_map<std::string, std::list<std::pair<std::string,std::string>>::iterator> fileMap;
        std::mutex mutex_;
};