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
    
    if(bind(sfd, &server_addr, sizeof(server_addr)) == -1)
        handle_error("bind");
    
    if(listen(sfd, LISTEN_BACKLOG) == -1)
        handle_error("listen");

    cfd = accept(sfd, 0, 0);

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
            send(cfd, buffer, 255, 0);
        }
        else if(fds[1].revents & POLLIN)
        {
            if(recv(cfd, buffer, 255, 0) == 0)
                return 0;
        }
        printf("%s", buffer);
    }

    return 0;
}
