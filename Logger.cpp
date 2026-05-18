#include "Logger.h"
#include <string>
#include <iostream>
#include <ctime>

Logger::Logger(){

}
Logger::~Logger(){

}
void Logger::log(const std::string& message){
    mutex_.lock();

    std::time_t now = time(nullptr); //return time (64 bit integer) into now
    std::tm* localtime = std::localtime(&now); //format "now" into the tm struct, where local time is a pointer to that struct

    char timestamp[20];

    std::strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", localtime);
    //"string format time" takes the struct locatime and formats it into readable text in the timestamp array

    std::cout << "[" << timestamp << "] " << message << "\n";

    mutex_.unlock(); 
}