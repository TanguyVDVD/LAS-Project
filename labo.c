#include <stdio.h>
#include <stdlib.h>

#include "header.h"
#include "utils_v2.h"

void start_zombie(void* port) {
    char port_str[4];
    snprintf(port_str, sizeof(port_str), "%d", *((int*) port));
    sexecl("./zombie", port_str);
}

int main(int argc, char *argv[]) {
    int i, j, port1, port2;
    pid_t pid1, pid2;
    
    i = randomIntBetween(0, PORTS_COUNT-1);
    j = randomIntBetween(0, PORTS_COUNT-1);

    while (i == j) {
        j = randomIntBetween(0, PORTS_COUNT);
    }

    // Selecting two random ports from ports
    // ports : hardcoded ports from header.h
    port1 = PORTS[i];
    port2 = PORTS[j];

    printf("%d %d\n", port1, port2);
    
    // Starting two zombies on different ports
    pid1 = fork_and_run1(start_zombie, &port1);
    pid2 = fork_and_run1(start_zombie, &port2);

    // Waiting the end of labo.c (EOF)
    int c;
    while ((c = getchar()) != EOF) {
        // Do nothing
    }

    // Killing process
    skill(pid1, SIGTERM);
    skill(pid2, SIGTERM);
    
    // Waiting the end of process
    swaitpid(pid1, NULL, 0);
    swaitpid(pid2, NULL, 0);
        
    return 0;
}