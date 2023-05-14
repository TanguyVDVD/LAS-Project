// GROUPE 23

// ABDI Abdulrazzak
// Vanbel Louis
// Vandervelden Tanguy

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
#define MAX_COMMAND_LEN_READ 2048

int* sockList;
int numSockets = 0;

//PRE:  l'adresse ip
//POST: parcour la liste des ports (PORTS) et se connecte sur les ports disponibles
//      si connecté, place les sockFD dans une liste
void initSocketServer(char *serverIP) {

    for (int port = PORTS[0]; port <= PORTS[PORTS_COUNT-1]; port++) {

        //Crée le socket
        int sockfd = ssocket();
        
        //Connexion au socket
        struct sockaddr_in addr;
        memset(&addr,0,sizeof(addr)); /* en System V */
        addr.sin_family = AF_INET;
        addr.sin_port = htons(port);
        inet_aton(serverIP,&addr.sin_addr);
        int ret = connect(sockfd, (struct sockaddr *) &addr, sizeof(addr));

        // Si connexion a fonctionne ajoute liste
        if (ret == 0) {

            printf("Zombie connecté sur le port : %d\n", port);

            //Ajout du sockFD à la liste
            numSockets++;
            sockList = realloc(sockList, numSockets * sizeof(int));
            if (sockList == NULL) perror("Erreur lors de l'allocation de mémoire");
            sockList[numSockets-1] = sockfd;

        } 

    }

}

//PRE:  /
//POST: fils qui écoute en boucle les sockets de la liste
//      affiche sur la sortie standard les réponse des sockets
//      utilise un poll pour ne pas être bloqué
void child_handler () {

    struct pollfd fds[numSockets];
    char buffer[MAX_COMMAND_LEN_READ];

    // Initialise poll
    for (int i = 0; i < numSockets; ++i)
    {
        fds[i].fd = sockList[i];
        fds[i].events = POLLIN;
    }

    int number_connected = numSockets;

    // Boucle à l'infini pour lire
    while (1) {

        int ret = spoll(fds, numSockets, 0);
        checkNeg(ret, "Error lors du spoll");

        for (int i = 0; i < numSockets; i++)
        {
            if (fds[i].revents & POLLIN)
            {
                // Lecture du socket
                int nbChar = sread(fds[i].fd, buffer, MAX_COMMAND_LEN_READ);

                // Verification reponse n'est pas vide si oui retire le zombie
                if (nbChar <= 0)
                {
                    number_connected--;
                }

                // Quite la boucle car plus de zombie tue le fils et le père
                if (number_connected<=0)
                {
                    pid_t ppid = getppid();
                    kill(ppid, SIGTERM);
                    exit(0);
                }

                // Ecriture sur la sortie standard
                swrite(1, buffer, nbChar);
            }
        }

    }

}


int main(int argc, char *argv[])
{
    // Vérification IP passée en paramètre
    if (argc < 2)
    {
        printf("Pas d'IP fournie en paramètre\n");
        exit(1);
    }

    // Récupération IP paramètre
    char *serverIP = argv[1];

    // Instancier tableau contenir sockets
    sockList = (int*) malloc(1 * sizeof(int));
    if (sockList == NULL) perror("Erreur lors de l'allocation de mémoire");

   // Connection socket selon nombre d'IP en paramètre
    for (int i = 0; i < argc-1; ++i)
    {
       initSocketServer(serverIP);
   }


   // Lancer fils écoute zombie
   pid_t childId = fork_and_run0(child_handler);

   char command[MAX_COMMAND_LEN];
   printf("Entrez les commandes pour les zombies : \n");

    // Boucle infini écriture père pour zombie
   while (1) 
   {
        // Lire entrée standard commande à passer aux zombies
        if (fgets(command, MAX_COMMAND_LEN, stdin) == NULL) {
            break;
        }

        // Ecriture commande différents zombies
        for (int i = 0; i < numSockets; i++) {
            swrite(sockList[i], command, strlen(command));
        }

    }

    // Tue le fils si sortie de la boucle (CTRL-D)
    skill(childId, SIGUSR2);

    // Ferme les différents sockets
    for (int i = 0; i < numSockets; i++) {
        close(sockList[i]);
    }

    // Libère le malloc contenant socket
    free(sockList);

    exit(0);
}