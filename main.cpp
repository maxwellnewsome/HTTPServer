#include "Server.h"


int main(){
    Server server(8080, 10, 64);
    server.start();
    return 0;
}