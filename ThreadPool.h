#pragma once
#include <vector>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <string>
#include <functional>
#include <thread>

class ThreadPool{
    public:
        ThreadPool(size_t threadCount);
        ~ThreadPool();
        
        void enqueue(std::function<void()> task);

    private:
        void workerLoop();
        
        std::vector<std::thread> workers; //vector of threads
        std::queue<std::function<void()>> tasks; //queue of functions to run

        std::mutex mutex_;
        std::condition_variable cv;
        bool stop = false;
};