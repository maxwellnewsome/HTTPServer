#include "LRUCache.h"
#include <string>
#include <mutex>
#include <utility>
#include <list>
#include <unordered_map>
#include <iostream>

LRUCache::LRUCache(size_t size){
    cacheSize = size;
}
LRUCache::~LRUCache(){};
bool LRUCache::get(const std::string& key, std::string& fileContents){
    mutex_.lock();
    auto it = fileMap.find(key); //map iterator
    if(it == fileMap.end()){
        mutex_.unlock();
        return false;
    }

    auto fileIt = it->second; //list iterator
    fileContents = fileIt->second;
    fileList.splice(fileList.begin(), fileList, fileIt); //moves the node in which fileIt points at to the front of the list
    mutex_.unlock();
    return true;
    
}
void LRUCache::put(const std::string& key, const std::string& fileContents){
    /*
    -check if key exists. if it does replace
    -check if list is full. if so, remove LRU (end of list)
    -put pair at front of list
    -get iterator for pair
    -put key value pair in map
    */
    mutex_.lock();

    auto mapIt = fileMap.find(key);

    if(mapIt != fileMap.end()){ //replace file contents if the file already exists in cache
         auto fileIt = mapIt->second;
        fileIt->second = fileContents;
        fileList.splice(fileList.begin(), fileList, fileIt); //move to front of list
        mutex_.unlock();
        return;
    } 

    if(fileList.size() >= cacheSize){ //remove from list AND map to make space for new file
        const std::string& backKey = fileList.back().first;
        fileMap.erase(backKey);
        fileList.pop_back();
    }
    fileList.push_front({key, fileContents});
    fileMap[key] = fileList.begin();

    mutex_.unlock();
}