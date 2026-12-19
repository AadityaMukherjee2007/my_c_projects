#include <stdio.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    // create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Webserver (socket)");
        return 1;
    }
    printf("Socket create successfully\n");
    
    //create the address to bind the socket to
    struct sockaddr_in host_addr;
    int host_addrlen = sizeof(host_addr);

    host_addr.sin_family = AF_INET;
    host_addr.sin_port = htons(PORT);
    host_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    // bind the socket to the address
    if (bind(sockfd, (struct sockaddr *)&host_addr, host_addrlen) != 0) {
        perror("Webserver (bind)");
        return 1;
    }
    printf("Socket successfully bound to address\n");
    
    // listen for incoming connections
    if (listen(sockfd, SOMAXCONN) != 0) {
        perror("Webserver (listen)");
        return 1;
    }
    printf("Server listening for connections\n");
    
    return 0;
}
