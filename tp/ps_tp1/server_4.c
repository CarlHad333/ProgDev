/*
 * Cursus CentraleSupélec - Dominante Informatique et numérique
 * 3IF1020 - Programmation système - TP n°1
 *
 * server_4.c
 * cc -o server_4 server_4.c
 */

// for printf()
#include <signal.h>
#include <stdio.h>
// For rand(), srand(), sleep(), EXIT_SUCCESS
#include <stdlib.h>
// For time()
#include <string.h>
#include <time.h>
// For getpid(), getppid()
#include <unistd.h>
// For bool
#include <stdbool.h>

volatile bool running = true;
int pipefd[2];

void message(void){
    printf("Message de Fin de la fonction message(). %d\n", getpid());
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
    // Installer le gestionnaire de signal pour SIGINT (kill)
    if (sigaction(SIGTERM, &sa, NULL) == -1) {
        perror("Error installing signal handler");
        exit(EXIT_FAILURE);
    }
    // Installer le gestionnaire de signal pour SIGCHLD (Appele du Fils)
    if (sigaction(SIGCHLD, &sa, NULL) == -1) {
        perror("Error installing signal handler");
        exit(EXIT_FAILURE);
    }

    // Installer le gestionnaire de signal pour SIGINT (kill -9)
    // if (sigaction(SIGKILL, &sa, NULL) == -1) {
    //     perror("Error installing signal handler");
    //     exit(EXIT_FAILURE);
    // }


    //Creation du Tube
    if (pipe(pipefd) == -1){
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    int pid = fork();

    if (pid == -1) {
        perror("Error in forking : \n");
        exit(EXIT_FAILURE);
    }
    if (pid){
        printf("I am the Father \n");
        close(pipefd[0]);  // Fermer le descripteur de lecture du tube (non utilisé par le père)
        int r = rand() % 100;
        // Boucle du père qui envoie des nombres entiers au fils
        while (running) {
            write(pipefd[1], &r, sizeof(int));  // Envoyer le nombre aléatoire
            printf("Father sent number: %d\n", r);
            sleep(1);
        }

        // Fermer le descripteur d'écriture du tube après avoir terminé
        close(pipefd[1]);
    } else {
        printf("I am the Child \n");
        close(pipefd[1]);  // Fermer le descripteur d'écriture du tube (non utilisé par le fils)
        
        // Boucle du fils qui lit les nombres envoyés par le père
        int received_number;
        
        while (read(pipefd[0], &received_number, sizeof(int)) > 0) {
            printf("Child received number: %d\n", received_number);
        }

        close(pipefd[0]);
    }

    // printf("Process ID: %d\n", getpid());
    // printf("Parent Process ID: %d\n", getppid());
    // printf("Process Group ID: %d\n", getpgrp());
    // printf("Random Number between 0 and 99: %d\n", r);
    // sleep(1);

    // printf("%s", "Nouveau Message\n");
    return EXIT_SUCCESS;
}

/*
La difference des messages affichés entre le père et le fils et seulement que lorsqu'on tue le père au début, les 2 messages de fin apparaissent.
Cependant, quand on tue le fils en premier, le message de fin du fils uniquement apparait.
Sans utiliser SIGCHLD, le message de fin du père ne s'affiche pas. Alors on doit envoyer un signal au père pour qu'il affiche son message.
*/