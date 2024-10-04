/*
 * Cursus CentraleSupélec - Dominante Informatique et numérique
 * 3IF1020 - Programmation système - TP n°1
 *
 * server_1.c
 * cc -o server_1 server_1.c
 */

// for printf()
#include <stdio.h>
// For rand(), srand(), sleep(), EXIT_SUCCESS
#include <stdlib.h>
// For time()
#include <time.h>
// For getpid(), getppid()
#include <unistd.h>

int main()
{
    printf("Hello\n");
    int r = rand() % 100;

    while (1) {
        printf("Process ID: %d\n", getpid());
        printf("Parent Process ID: %d\n", getppid());
        printf("Process Group ID: %d\n", getpgrp());
        printf("Random Number between 0 and 99: %d\n", r);
        sleep(1);
    }

    printf("%s", "Nouveau Message\n");
    return EXIT_SUCCESS;
}

/* 1.1) Générateur de nombre aléatoires :
   186    6058    6058     186 pts/0       6058 S+     911   0:00 ./server_1
   Le Processus Père est le "/bin/zsh -i"
   Je constate que les numéros de groupe ont le même ID que le PID du processus. */

// Le programme s'est arrêté. Tout est bon :)