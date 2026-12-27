#include <sys/socket.h>
#include <iostream>
#include <netinet/in.h>
#include <string>
#include <cstring>
#include <unistd.h>


int main(int argc, char* argv[]){
    int port;
    if (argc == 1){
        port = 5080;
    }
    else{
        port = std::stoi(argv[1]);
    }


    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    if(bind(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr))< 0){
        std::cerr << "Bind failed\n";
        return 1;
    }
    if (listen(socket_fd, 5) < 0) {
        std::cerr << "Listen failed\n";
        return 1;
    }

    std::cout << "Server started on port: " <<  port << "\n";
    while (true){
        struct sockaddr_in clientAddress;
        socklen_t clientAddressLen = sizeof(clientAddress);
        int client_fd = accept(socket_fd, (struct sockaddr *)&clientAddress, &clientAddressLen);
        if (client_fd < 0){
            std::cerr << "Accept failed\n";
            continue;
        }

        char buffer[1024] = {0};
        read(client_fd, buffer, sizeof(buffer)-1);
        std::string request(buffer);

        std::string path = "/";
        if (request.find("GET / ") != std::string::npos){
            path = "/";
        }
        else if (request.find("GET /") != std::string::npos){
            size_t start = request.find("GET /") + 5;
            size_t end = request.find(" ", start);
            path = request.substr(start, end - start);
        }

        std::string response;
        if (path == "/"){
            response = "HTTP/1.1 200 Okay\r\nContent-Type: text/html; charset=ISO-8859-4 \r\n\r\n<h1>Welcome to my site!</h1>";
;
        }
        else{
            response = "HTTP/1.1 404 Not Found\r\nContent-Type: text/html; charset=ISO-8859-4 \r\n\r\n<h1>404 Not Found, you entered the wrong door!</h1>";
        }
        write(client_fd, response.c_str(), response.length());

        close(client_fd);
    }

    close(socket_fd);   
    return 0;
}