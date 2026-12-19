#include <stdio.h>
#include <errno.h>
#include <sys/socket.h>

int main() {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Webserver (socket)");
        return 1;
    }
    printf("Socket create successfully!\n");
    return 0;
}
