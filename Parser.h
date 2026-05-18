#pragma once
#include <string>

struct HttpRequest {
            std::string method;
            std::string path;
            std::string version;
        };

class Parser{
    public:
        Parser();
        ~Parser();
        HttpRequest parse(const std::string& message); 
    private:
        

};