#include "include/main.h"
int handle_chat_session(int connfd) {
    char buff[MAX];

    int n = 0;

    while (1) {
        bzero(buff, MAX);

        n = read(connfd, buff, sizeof(buff));
        if (n < 0) {
            perror("failed to read from client...");
            return -1;
        } else if (n == 0) {
            printf("peer closed socket or successful completion\n");
            return 0;
        }

        printf("From client:\n%s\n\n", buff);
        bzero(buff, MAX);
        // n = 0;
        char body[] = "<h1>hey</h1>";
        int content_length = strlen(body);
        sprintf(buff, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: %d\r\nConnection: close\r\n\r\n%s",
                content_length, body);

        if (write(connfd, buff, strlen(buff)) < 0) {
            perror("failed to write to client...");
            return -1;
        }

        if (strncmp("exit", buff, 4) == 0) {
            printf("The end.....or is it?\n");
            break;
        }
    }
    return 0;
}

int start_server() {
    int sockfd, connfd;
    unsigned int len;
    struct sockaddr_in servaddr, cli;

    // localhost tcp autoprotocol
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("failed to create socket...\n");
        return -1;
    }
    printf("Socket creation success\n");

    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &(int){1}, sizeof(int)) < 0) {
        perror("setsockopt(SO_REUSEADDR) failed");
    }

    // assign IP, PORT
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    if ((bind(sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr))) != 0) {
        perror("socket bind failed...");
        return -1;
    } else
        printf("Socket successfully binded..\n");

    if ((listen(sockfd, 5)) < 0) {
        perror("failed to listen on socket...");
        return -1;
    }
    printf("server listening...\n");
    len = sizeof(cli);

    connfd = accept(sockfd, (struct sockaddr*)&cli, &len);
    if (connfd < 0) {
        perror("server accept failed...\n");
        return -1;
    }
    printf("client packet accepted...\n");

    handle_chat_session(connfd);
    close(connfd);
    close(sockfd);

    return 0;
}