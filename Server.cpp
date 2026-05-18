#include "Server.h"
#include <netinet/in.h> //sockaddr_in, AF_INET, INADDR_ANY, htons()
#include <sys/socket.h> //socket(), bind(), listen(), accept(), recv(), send()
#include <unistd.h>
#include <fstream> //std::ifstream
#include <sstream> //std::ostringstream
#include <cstdio>

Server::Server(int port, int threadCount, int cacheSize) 
    :   pool_(threadCount),
        logger_(),
        cache_(cacheSize),
        parser_(),
        socketFd(-1)
    {
    socketFd = socket(AF_INET, SOCK_STREAM, 0);
    if(socketFd < 0) printf("socket() failed");
    //if(socketFd < 0) throw std::runtime_error("socket() failed");
    //AF_INET: address family (IPv4)
    //SOCK_STREAM: socket type (TCP)
    //0: protocol, pick default type which is TCP
    sockaddr_in addr = {
        .sin_family = AF_INET,
        .sin_port = htons(port), //converts from host byte order to network byte order. 8080 is convention for local host
        .sin_addr = {INADDR_ANY} //accept connections from any of this machines network interfaces (wifi, ethernet). nested initialization (sin_addr is a struct)
    };

    int bindResult = bind(socketFd, (sockaddr*)&addr, sizeof(addr)); /*cast addr to a sockaddr pointer. Bind takes in mutliple address families, so it will access the first struct,
    then find out the address family it is dealing with*/
    if(bindResult < 0) printf("bind() failed");
    //bind(): connects socket to an IP address (the machine) and a port (process/program)


    int listenResult = listen(socketFd, 128); //preps backlog for connections. It allows up to 128 connections at once.
    if(listenResult < 0) printf("listen() failed");

    printf("Server listening on port: %d\n", port);
}

Server::~Server(){
    if(socketFd >= 0) close(socketFd); //dont close on a negative socket
}
void Server::handleClient(int clientFd){
    /* 
    order of operations:
    1. recv
    2. parse
    3. cache/disk
    4. send 
    5. log
    */
    char buffer[4096];
    ssize_t bytesRead = recv(clientFd, buffer, sizeof(buffer), 0); //puts bytes from client into buffer (char array) and returns amount of bytes read

    if(bytesRead <= 0){
        close(clientFd);
        return;
    }
    std::string rawRequest(buffer, bytesRead); //makes buffer a string type
    HttpRequest parsedStruct = parser_.parse(rawRequest); //use . as we have the struct object itself, not a pointer to it
    std::string filepath = "static" + parsedStruct.path;

    int statusCode;
    std::string statusText;
    std::string fileContents;

    if(parsedStruct.method != "GET"){
        statusText = "Method not allowed";
        statusCode = 405;
    }
    else{
        bool found = cache_.get(filepath, fileContents);
        if(!found){ //if file is not in cache, must do a disk search and place file into cachce
        fileContents = readFile(filepath);
        cache_.put(filepath, fileContents);
        }
        if(fileContents == ""){
            statusText = "File not found";
            statusCode = 404;
        }
        else{
            statusText = "OK";
            statusCode = 200;
        }
    }
    std::string response = buildResponse(statusCode, statusText, fileContents, parsedStruct.path);
    send(clientFd, response.data(), response.size(), 0); //response.data() converts string to const char* (pointer to raw bytes)

    logger_.log(parsedStruct.method + " " + parsedStruct.path + " " + std::to_string(statusCode));
    close(clientFd);
}
void Server::start(){
    while(true){ //loop that continues to wait and accept connections from client to server
        int clientFd = accept(socketFd, nullptr, nullptr); //accept() return specific connections between client and server
        if(clientFd < 0) continue; //accept() failed, skip to end of loop and try again

        pool_.enqueue([this, clientFd](){
            handleClient(clientFd);
        });
    }
}
std::string Server::readFile(const std::string& filepath){
    std::ifstream file(filepath, std::ios::binary); //opens file for reading, and can now handle any type of bytes. reads them as raw bytes
    if(!file.is_open()) return ""; //checks if file opened successfully

    std::ostringstream outStream; //a stream you can write into and extract as a string at the end
    outStream << file.rdbuf(); //rdbuf() returns a pointer to the files internal read buffer, then << reads entire file and inputs into outStream
    return outStream.str(); //turns the stream into a string
}
std::string Server::buildResponse(int statusCode, const std::string& statusText, const std::string& body, const std::string& filepath){
    std::ostringstream responseStream;
    std::string contentType = getContentType(filepath);
    
    responseStream << "HTTP/1.1 "  << statusCode << " " << statusText << "\r\n"; //status line
    responseStream << "Content-Length: " << body.size() << "\r\n";
    responseStream << "Content-Type: " << contentType << "\r\n";
    responseStream << "Connection: close\r\n"; //telling browser that I close the connection after one response
    responseStream << "\r\n";
    responseStream << body;

    return responseStream.str();
}

std::string Server::getContentType(const std::string& path){
    if(path.ends_with(".html")) return "text/html";
    if(path.ends_with(".css"))  return "text/css";
    if(path.ends_with(".pdf")) return "application/pdf";
    if (path.ends_with(".js"))   return "application/javascript";
    if (path.ends_with(".json")) return "application/json";
    if (path.ends_with(".png"))  return "image/png";
    if (path.ends_with(".jpg"))  return "image/jpeg";
    if (path.ends_with(".ico"))  return "image/x-icon";
    return "text/plain";
}
