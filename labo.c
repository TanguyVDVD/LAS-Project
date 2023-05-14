#include <stdio.h>
#include <stdlib.h>

#include "header.h"
#include "utils_v2.h"

//PRE:  un numéro de port
//POST: lance un zombie avec le numéro de port en argument
void start_zombie(void* port) {
    char port_str[5];
    snprintf(port_str, sizeof(port_str), "%d", *((int*) port));
    sexecl("./zombie", "zombie", port_str, (char*) NULL);
}

int main(int argc, char *argv[]) {
    int i, j, port1, port2;
    pid_t pid1, pid2;
    
    i = randomIntBetween(0, PORTS_COUNT-1);
    j = randomIntBetween(0, PORTS_COUNT-1);

    while (i == j) {
        j = randomIntBetween(0, PORTS_COUNT);
    }

    // Selection deux ports aléatoirements à partir de la liste PORTS
    port1 = PORTS[i];
    port2 = PORTS[j];
    
    // Démarre deux zombies sur different ports
    pid1 = fork_and_run1(start_zombie, &port1);
    pid2 = fork_and_run1(start_zombie, &port2);

    // Attends la fin de labo.c (EOF)
    int c;
    while ((c = getchar()) != EOF) {
        // Fait rien
    }

    // Tue les processus
    skill(pid1, SIGINT);
    skill(pid2, SIGINT);
    
    // Attends la fin des processus
    swaitpid(pid1, NULL, 0);
    swaitpid(pid2, NULL, 0);

    exit(0);
}