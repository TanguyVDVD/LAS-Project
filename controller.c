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

#define MAX_COMMAND_LEN 1024
#define MAX_COMMAND_LEN_READ 2000

int* sockList;
int numSockets = 0;

void initSocketServer(char *serverIP, int **sockets, int *size) {

    for (int port = PORTS[0]; port <= PORTS[PORTS_COUNT-1]; port++) {

        int sockfd = ssocket();
        
        struct sockaddr_in addr;
        memset(&addr,0,sizeof(addr)); /* en System V */
        addr.sin_family = AF_INET;
        addr.sin_port = htons(port);
        inet_aton(serverIP,&addr.sin_addr);
        int ret = connect(sockfd, (struct sockaddr *) &addr, sizeof(addr));

        if (ret == 0) {

            printf("Zombie connecté sur le port : %d\n", port);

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
    char buffer[MAX_COMMAND_LEN_READ];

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
                int nbChar = sread(fds[i].fd, buffer, MAX_COMMAND_LEN_READ);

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


int main(int argc, char *argv[])
{
    // Vérification IP passée en paramètre
    if (argc < 2)
    {
        printf("%s\n", "No ServerIP\n");
        exit(1);
    }


    // Récupération IP paramètre
	char *serverIP = argv[1];

    // Instancier tableau contenir sockets
    sockList = (int*) malloc(1 * sizeof(int));

    int *sockets;
   int size;


   // Connection socket selon nombre d'IP en paramètre
   for (int i = 0; i < argc-1; ++i)
   {
       initSocketServer(serverIP, &sockets, &size);
   }


   // Lancer fils écoute zombie
    pid_t childId = fork_and_run0(child_handler);

    char command[MAX_COMMAND_LEN];
    printf("Entrez les commandes pour les zombies : \n");

    // Boucle écritre père pour zombie
    while (1) {

        // Lire entrée standard commande à passer aux zombies
        if (fgets(command, MAX_COMMAND_LEN, stdin) == NULL) {
            break;
        }

        // Ecriture commande différents zombies
        for (int i = 0; i < size; i++) {
            swrite(sockets[i], command, strlen(command));
        }

    }

    // Tue le fils si sortie de la boucle (CTRL-D)
    skill(childId, SIGUSR2);

    // Ferme les différents sockets
    for (int i = 0; i < size; i++) {
        close(sockets[i]);
    }

    // Libère le malloc contenant socket
    free(sockets);

	exit(0);
}