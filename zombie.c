#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#include "utils_v2.h"
#include "header.h"

#define BACKLOG 5
#define BUFFER_SIZE 1024

int* my_array_ino_process;
int number_procces =0;
int server_fd;

//PRE:  un socket connexion du accept 
//POST: Crée un sous processus dont l'entrée, la 
//      sortie et l'erreur standard sont envoyé vers le socket
void child_handler (void* val_socket) {

    int id_socket = *(int *) val_socket;

    dup2(id_socket,STDIN_FILENO); // Remplace l'entrée standard 
    dup2(id_socket,STDOUT_FILENO); // Remplace la sortie standard 
    dup2(id_socket,STDERR_FILENO); // Remplace l'erreur standard

    sclose(id_socket);
    sexecl("/bin/bash", "programme_inoffensif.sh", NULL);  

}

//PRE:  le signal
//POST: ferme tout les sous processus, et envoie un CTRL C au controller
//      tue le zombie et exit
void handle_signal(int sig) {

    // Le message CTRL-C
    char* ctrl_c = "\x03";

    // Tue les programme_inoffensifs
    for (int i = 0; i < number_procces; ++i)
    {
        kill(my_array_ino_process[i], SIGTERM);
    }

    // Envoie le CTRL-C au controller
    swrite(server_fd, &ctrl_c, strlen(ctrl_c));

    pid_t ppid = getppid();
    kill(ppid, SIGTERM);
    exit(0);
}

//PRE:  un numéro de port
//POST: bind un socket et écoute
//RES : retourne le SocketFD
int initSocketServer(int port_number) {
    int  server_fd = ssocket();

    int option = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &option, sizeof(int));

    sbind(port_number , server_fd);

    // Ecoute les connexions
    slisten(server_fd, BACKLOG) ;

    printf("zombie tourne sur %d\n", port_number);

    return server_fd;
}

//PRE:  un nombre d'argument et un tableau d'arguments
//POST: choisi aléatoirement un port parmi la liste PORTS si aucun n'est 
//      passé en paramètre et se connect
//      se connect au port si passé en paramètre
//RES:  le numéro du port
int get_port_number(int argc, char *argv[]) {
    int port_number;

    // Si un numéro de port est spécifié utilise se port 
    if (argc > 1) {
        port_number = atoi(argv[1]);
    }
    
    // Sinon, choisi un numéro aléatoire parmis les dix ports
    else {
        int index = randomIntBetween(0, PORTS_COUNT-1);
        port_number = PORTS[index];
    }

    return port_number;
}

int main(int argc, char *argv[]) {

    int port_number;
    int opt = 1;

    // Table pour contenir les pids des processus
    my_array_ino_process = (int*) malloc(1 * sizeof(int));
    if (my_array_ino_process == NULL) perror("Erreur lors de l'allocation de mémoire");

    // Fonction pour récupérer le port et se connecter dessus
    port_number = get_port_number(argc, argv);
    server_fd = initSocketServer(port_number);   

    // Set up des spécifications
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt failed");
        exit(1);
    }

    // Arme un signal avec un handler
    signal(SIGINT, handle_signal);

    while (1) {

        // Attends pour une connexion et accepte
        int new_socket = saccept(server_fd);

        // Lance le processus fils
        pid_t childId = fork_and_run1(child_handler, &new_socket);

        number_procces++;

        // Place le pid du fils dans un tableau
        my_array_ino_process = realloc(my_array_ino_process, number_procces * sizeof(int));
        if (my_array_ino_process == NULL) perror("Erreur lors de l'allocation de mémoire");

        my_array_ino_process[number_procces-1] = childId;

    }

    // Libère le malloc
    free(my_array_ino_process);
    exit(0);
}
