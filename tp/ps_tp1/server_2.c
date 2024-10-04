/*
 * Cursus CentraleSupélec - Dominante Informatique et numérique
 * 3IF1020 - Programmation système - TP n°1
 *
 * server_2.c
 * cc -o server_2 server_2.c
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
Pour kill -s INT *PID*, j'ai obtenu le message
En revanche, en effectuant kill *PID*, je n'ai pas obtenu le message
*/

/*
Pour la commande kill -s KILL ou bien kill -9, le message n'a pas été affiché.

On ne peut pas mettre SIGKILL comme signal. Même si la compilation passe, on obtient une erreur "Invalid Argument" si on essaye de faire marche le fichier .c .
Il ne peut pas être intercepté, bloqué ou ignoré.
Cette fonction est conçue pour garantir qu'il existe toujours un moyen d'arrêter de force un processus qui se comporte mal ou qui refuse de se terminer.
*/

/*
En faisant kill *PPID*, le processus père ne s'arrête pas.
Cependant, en faisant kill -s KILL *PPID*, le premier terminal se ferme puisque l'id du père de ma commande vient à partir du server_2.c. C'est logique.
*/

/*
Après avoir modifier running :
Notre programme ne s'arrête pas avec un CTRL-C. Il continue à fonctionner.
Notre programme ne s'arrête pas avec un kill *PID*. Il continue à fonctionner.
Notre programme s'arrête avec un kill -9. Le programme ne fonctionne plus et nous donne "[1]    32261 killed     ./server_2".
*/

/*
La fonction atexit() est activé après un CTRL-C. Le message apparait.
La fonction atexit() est activé après un kill *PID*. Le message apparait.
La fonction atexit() n'est pas activé après un kill -9 *PID*. Le message n'apparait pas. C'est logique car la commande kill -9 PID arrête directement le programme sans accéder
au fonction de fin. On execute cette commande seulement quand on est certain d'arrêter un programme qu'on veut pas qui s'éxecute.
*/