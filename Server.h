#pragma once
#include <string>
#include "Logger.h"
#include "Parser.h"
#include "LRUCache.h"
#include "ThreadPool.h"



class Server {
    public:
        Server(int port, int threadCount, int cacheSize);
        ~Server();
        
        void start();

    private:
        void handleClient(int clientFd);
        std::string readFile(const std::string& path); //get file path and return contents of file
        std::string buildResponse(int statusCode, const std::string& statusText, const std::string& body, const std::string& filepath); //pass body by reference. for big files a copy would waste memory
        std::string getContentType(const std::string& path);

        
        int socketFd;

        ThreadPool pool_;
        Logger logger_;
        LRUCache cache_;
        Parser parser_;


};