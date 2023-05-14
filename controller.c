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
#include "header.h"

#define MAX_ZOMBIES 10
#define MAX_COMMAND_LEN 1024

int* sockList;
int numSockets = 0;

//un fork le père lit le fils écrit ou inversément

void initSocketServer(char *serverIP, int **sockets, int *size) {

    printf("passage");

    for (int port = PORTS[0]; port <= PORTS[PORTS_COUNT-1]; port++) {

        int sockfd = ssocket();
        
        struct sockaddr_in addr;
        memset(&addr,0,sizeof(addr)); /* en System V */
        addr.sin_family = AF_INET;
        addr.sin_port = htons(port);
        inet_aton(serverIP,&addr.sin_addr);
        int ret = connect(sockfd, (struct sockaddr *) &addr, sizeof(addr));

        if (ret == 0) {

            printf("Zombie connecté au port : %d\n", port);

            numSockets++;
            sockList = realloc(sockList, numSockets * sizeof(int));
            sockList[numSockets-1] = sockfd;

        } 

    }

    *sockets = sockList;
    *size = numSockets;

}


void child_handler () {

    struct pollfd fds[numSockets];
    char buffer[2000];

    for (int i = 0; i < numSockets; ++i)
    {
        fds[i].fd = sockList[i];
        fds[i].events = POLLIN;
    }

    int number_connected = numSockets;

    
    while (1) {

        int test = spoll(fds, numSockets, 0);

        for (int i = 0; i < numSockets; i++)
        {
            if (fds[i].revents & POLLIN)
            {
                int nbChar = sread(fds[i].fd, buffer, 2000);

                if (nbChar <= 0)
                {
                    number_connected--;
                    pid_t ppid = getppid();
                    kill(ppid, SIGTERM);
                    exit(0);
                }

                swrite(1, buffer, nbChar);
            }
        }

        if (number_connected<=0)
        {
            break;
        }
    
    }
  
}


//fils zombie boucle à l'infini sur le read

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("%s\n", "No ServerIP\n");
        exit(1);
    }

	char *serverIP = argv[1];

    sockList = (int*) malloc(1 * sizeof(int));

    int *sockets;
   int size;

   for (int i = 0; i < argc-1; ++i)
   {
       initSocketServer(serverIP, &sockets, &size);
   }

    pid_t childId = fork_and_run0(child_handler);

    char command[MAX_COMMAND_LEN];

    while (1) {

        printf("Entrez une commande: \n");

        if (fgets(command, MAX_COMMAND_LEN, stdin) == NULL) {
            break;
        }

        for (int i = 0; i < size; i++) {
            swrite(sockets[i], command, strlen(command));
        }

    }

    skill(childId, SIGUSR2);

    for (int i = 0; i < size; i++) {
        close(sockets[i]);
    }

    free(sockets);

	exit(0);

    // -1 tu le zombie sigint tue les sous processus
}