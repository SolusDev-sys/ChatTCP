#include <sys/socket.h>
#include <stdlib.h>
#include <stdio.h>
#include <arpa/inet.h>
#include <poll.h>
#include <unistd.h>

#define LISTEN_BACKLOG 5

#define handle_error(msg) \
    do { perror(msg); exit(EXIT_FAILURE); } while (0)

int main ()
{
    int sfd, cfd;

    sfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sfd == -1)
        handle_error("socket");

    struct sockaddr_in server_addr =
    {
        AF_INET,
        htons(9999),
        0
    };

    connect(sfd, &server_addr, sizeof(server_addr));

    struct pollfd fds[2] = {
        {
            0,
            POLLIN,
            0
        },
        {
            cfd,
            POLLIN,
            0
        }
    };

    for(;;)
    {
        char buffer[256] = { 0 };

        poll(fds, 2, 40000);

        if(fds[0].revents & POLLIN)
        {
            read(0, buffer, 255);
            send(sfd, buffer, 255, 0);
        }
        else if(fds[1].revents & POLLIN)
        {
            if(recv(sfd, buffer, 255, 0) == 0)
                return 0;
            printf("%s\n", buffer);
        }
    }
    
    return 0;
}
