/*
 * Cursus CentraleSupélec - Dominante Informatique et numérique
 * 3IF1020 - Programmation système - TP n°1
 *
 * server_3.c
 * cc -o server_3 server_3.c
 */

// for printf()
#include <signal.h>
#include <stdio.h>
// For rand(), srand(), sleep(), EXIT_SUCCESS
#include <stdlib.h>
// For time()
#include <time.h>
// For getpid(), getppid()
#include <unistd.h>
// For bool
#include <stdbool.h>

volatile bool running = true;

void message(void){
    printf("Message de la fonction message().\n");
}

void signal_receiver(int signal_number){
    printf( "Signal Number : %d\n", signal_number);
    printf("Signal Received \n");
    running = false;
}

int main()
{
    atexit(message);
    printf("Hello\n");
    int r = rand() % 100;
    int pid = fork();

    // Définir une structure sigaction
    struct sigaction sa;
    sa.sa_handler = signal_receiver;  // Associer la fonction de gestion du signal
    sigemptyset(&sa.sa_mask);    // Vider le masque de signaux
    sa.sa_flags = 0;                 // Aucun drapeau spécial

    // Installer le gestionnaire de signal pour SIGINT (Ctrl + C)
    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("Error installing signal handler");
        exit(EXIT_FAILURE);
    }

    if (sigaction(SIGTERM, &sa, NULL) == -1) {
        perror("Error installing signal handler");
        exit(EXIT_FAILURE);
    }

    // if (sigaction(SIGKILL, &sa, NULL) == -1) {
    //     perror("Error installing signal handler");
    //     exit(EXIT_FAILURE);
    // }

    while (running) {
        if (pid){
            printf("I am the Father \n");
        }
        if (pid == 0) {
            printf("I am the Child \n");
        }
        if (pid == -1) {
            perror("Error in forking : \n");
            exit(EXIT_FAILURE);
        }
        printf("Process ID: %d\n", getpid());
        printf("Parent Process ID: %d\n", getppid());
        printf("Process Group ID: %d\n", getpgrp());
        printf("Random Number between 0 and 99: %d\n", r);
        sleep(1);
    }

    printf("%s", "Nouveau Message\n");
    return EXIT_SUCCESS;
}


/*
On peut constater que le numero de groupe est associé principalement au PID du père.
Process ID du père est le même que celui du groupe et le Parent Process ID du Fils est le même que celui de Groupe qu'il est.
Alors le Fils et le Père sont dans le même process groupe. De plus, le père est le leader du process groupe.
*/

/*
Quand on envoie un signal comme on a fait maintenant avec CTRL-C, le processus est envoyé au groupe et non pas à un processus précis.
Ca veut dire que tout les membres du groupes recoivent le même signal et donc tous s'arrête (Ici les 2).
*/