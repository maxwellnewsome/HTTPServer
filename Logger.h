#pragma once
#include <string>
#include <mutex>

class Logger{
    public:
        Logger();
        ~Logger();
        void log(const std::string& message); //pass by reference to avoid copies every log

    private:
        std::mutex mutex_;
};
