#include "ThreadPool.h"
#include <stdio.h>
#include <thread>
#include <string>
#include <condition_variable>
#include <vector>
#include <mutex>
#include <queue>
#include <functional>

ThreadPool::ThreadPool(size_t threadCount){
    for(int i = 0; i < threadCount; i++){
        workers.emplace_back(&ThreadPool::workerLoop, this); //build thread with function and the instance to call function on
        //emplace_back creates the thread in place, avoiding copying and then moving into correct memory location
    }
}
ThreadPool::~ThreadPool(){
    mutex_.lock();
    stop = true;
    mutex_.unlock();

    cv.notify_all();

    for(int i = 0; i < workers.size(); i++){
        workers[i].join();
    }
}
void ThreadPool::enqueue(std::function<void()> task){
    mutex_.lock();
    tasks.push(task);
    mutex_.unlock();

    cv.notify_one();
}

void ThreadPool::workerLoop(){
    while(true){
        std::function<void()> task;

        std::unique_lock<std::mutex> lock(mutex_); //unique lock wrapper which locks on creation and unlokcs when out of scope for you
        //wait(lock, predicate) require a unique_lock
        cv.wait(lock, [this](){
            return stop || !tasks.empty(); //will acquire lock and not wait if stop is true or if queue is no empty
        });

        if(stop && tasks.empty()){
            lock.unlock();
            return;
         } //workerLoop for thread should return if stop is true and tasks queue is fully empty

        task = tasks.front(); //get item at front of queue
        tasks.pop(); //remove item from queue
        lock.unlock(); //unlock before running task so that other workerLoop threads can acquire lock and run a task

        task();
    }
}

/*
- Make vector of threads so that I can join them at the end
- Make queue of functions that each thread will call (server will enqueue with a handleClient() function to call)
- Each thread runs workerLoop, waiting until wakened and predicate is true (stop is true, or there is a task in queue)
- If woken and stop is true, it will call task until tasks are empty (threads take turns and lock after each call to task()) and it can finally return. It will never sleep while stop is true
    but it will "wait" for lock to be acquired
- If woken and tasks queue is not empty but stop is false, it will call the task then sleep again from wait
*/
