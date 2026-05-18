#include "Parser.h"
#include <sstream>

Parser::Parser(){};
Parser::~Parser(){};

HttpRequest Parser::parse(const std::string& message){
    HttpRequest request;

    /*example request:  GET /index.html HTTP/1.1
                        Host: localhost:8080
                        User-Agent: Mozilla/5.0
                        Accept: text/html*/ 
    std::istringstream stream(message); //creates a stream object
    stream >> request.method >> request.path >> request.version; //stops at each whitespace, inputting the values read into each struct varibale
    return request;
}
