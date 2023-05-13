#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <time.h>
#include <poll.h>

#include "utils_v2.h"

#define MAX_ZOMBIES 10
#define MAX_COMMAND_LEN 1024

volatile int size_sockets = 0;
volatile int *sockets_tab;

//un fork le père lit le fils écrit ou inversément

void initSocketServer(char *serverIP, int startPort, int endPort, int **sockets, int *size) {
    
    int *sockList = malloc(1 * sizeof(int));
    int numSockets = 0;
    printf("controller co sur passage\n");

    for (int port = startPort; port <= endPort; port++) {

        int sockfd = ssocket();

        printf("controller co sur passage 2\n");
        
        struct sockaddr_in addr;
        memset(&addr,0,sizeof(addr)); /* en System V */
        addr.sin_family = AF_INET;
        addr.sin_port = htons(port);
        inet_aton(serverIP,&addr.sin_addr);
        int ret = connect(sockfd, (struct sockaddr *) &addr, sizeof(addr));

        if (ret == 0) {
            numSockets++;
            sockList = realloc(sockList, numSockets * sizeof(int));
            sockList[numSockets-1] = sockfd;

        } 

    }

    *sockets = sockList;
    *size = numSockets;

}


void child_handler () {
  /* PROCESSUS ENFANT */

    struct pollfd fds[size_sockets];
    char buffer[2000];

    for (int i = 0; i < size_sockets; ++i)
    {

        fds[i].fd = sockets_tab[i];
        fds[i].events = POLLIN;
        //fds_invalid[i] = false;

    }

    
    while (1) {

        spoll(fds, size_sockets, 0);

        for (int i = 0; i < size_sockets; i++)
        {
            if (fds[i].revents & POLLIN)
            {
                int nbChar = sread(fds[i].fd, buffer, 2000);

                swrite(1, buffer, nbChar);
            }
        }
    
    }
  
}


//fils zombie boucle à l'infini sur le read

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("%s\n", "Usage argv[0] ServerIP ServerPort");
        exit(1);
    }


	char *serverIP = argv[1];
	int startPort = 8000;
    int endPort = 8010;

    int *sockets;
   int size;

   initSocketServer(serverIP, startPort, endPort, &sockets, &size);

   sockets_tab = sockets;
   size_sockets = size;

    printf("Number of sockets: %d\n", size);
    for (int i = 0; i < size; i++) {
        printf("Socket %d: %d\n", i+1, sockets[i]);
    }

    pid_t childId = fork_and_run0(child_handler);

    char command[MAX_COMMAND_LEN];

    while (1) {

        printf("Entrez une commande: ");

        fgets(command, MAX_COMMAND_LEN, stdin);

        for (int i = 0; i < size; i++) {
            swrite(sockets[i], command, strlen(command));
        }
    }

    skill(childId, SIGUSR2);

    for (int i = 0; i < size; i++) {
        close(sockets[i]);
    }
    free(sockets);

	return 0;
}