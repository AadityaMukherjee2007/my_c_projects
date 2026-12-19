#include <stdio.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    char buffer[BUFFER_SIZE];
    char resp[] = "HTTP/1.0 200 OK\r\n"
"Server: webserver-c\r\n"
"Content-type: text/html\r\n\r\n"
"<html>hello, world</html>\r\n";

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

    // create client address
    struct sockaddr_in client_addr;
    int client_addrlen = sizeof(client_addr);

    // bind the socket to the address

    int opt = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1) {
        perror("Webserver (setsockopt)");
        return 1;
    }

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

    while (1) {
        // accepting incoming connections
        int newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, (socklen_t *)&client_addrlen);
        if (newsockfd < 0) {
            perror("Webserver (accept)");
            close(newsockfd);
            continue;
        }
        printf("Connection accepted\n");
        
        // get client address
        
        /*int sockn = getsockname(newsockfd, (struct sockaddr *)&client_addr , (socklen_t *)&client_addrlen);

        if (sockn < 0) {
            perror("Webserver (getsockname)");
            close(newsockfd);
            continue;
        }*/
        
        // read from the socket
        int valread = read(newsockfd, buffer, BUFFER_SIZE - 1);
        if (valread < 0) {
            perror("Webserver (read)");
            close(newsockfd);
            continue;
        }
        buffer[valread] = '\0';

        // read the request
        char method[16], uri[256], version[16];
        if (sscanf(buffer, "%15s %255s %15s", method, uri, version) != 3) {
            close(newsockfd);
            continue;
        }
        printf("[%s:%u] %s %s %s\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port), method, uri, version);

        // write to the socket
        int valwrite = write(newsockfd, resp, strlen(resp));
        if (valwrite < 0) {
            perror("Webserver (write)");
            close(newsockfd);
            continue;
        }
        
        close(newsockfd);
    }

    return 0;
}
