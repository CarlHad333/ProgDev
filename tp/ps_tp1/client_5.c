/*
 * Cursus CentraleSupélec - Dominante Informatique et numérique
 * 3IF1020 - Programmation système - TP n°1
 *
 * client_5.c
 * cc -o client_5 client_5.c
 */

// for printf()
#include <fcntl.h>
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

void message(void){
    printf("Message de Fin du Client. \n");
}

void signal_receiver(int signal_number){
    printf( "Signal Number : %d\n", signal_number);
    printf("Signal Received \n");

    running = false;
}

int main()
{   printf("Client ON \n");
    atexit(message);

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
    if (sigaction(SIGPIPE, &sa, NULL) == -1) {
        perror("Error installing signal handler");
        exit(EXIT_FAILURE);
    }

    char *myfifo = "/config/workspace/prog-dev-demarrage/tp/ps_tp1/myfifo";

    int fifo = open(myfifo, O_RDONLY);

    while (running) {
        int r;
        ssize_t bytes = read(fifo, &r, sizeof(r));
        if (bytes > 0) {
            printf("Received number: %d\n", r);
        } else if (bytes == 0) {
            printf("Server closed the connection.\n");
            break;
        } else {
            perror("Error");
            break;
        }
    }
    close(fifo);

    return EXIT_SUCCESS;
}