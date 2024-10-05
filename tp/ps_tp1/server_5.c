/*
 * Cursus CentraleSupélec - Dominante Informatique et numérique
 * 3IF1020 - Programmation système - TP n°1
 *
 * server_5.c
 * cc -o server_5 server_5.c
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
// For Server
#include <fcntl.h>
#include <sys/stat.h>

volatile bool running = true;

void message(void){
    printf("Message de Fin du Serveur. \n");
}

void signal_receiver(int signal_number){
    printf( "Signal Number : %d\n", signal_number);
    printf("Signal Received \n");
    running = false;
}

int main()
{
    printf("Server ON \n");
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

    int pid = fork();

    char *myfifo = "/config/workspace/prog-dev-demarrage/tp/ps_tp1/myfifo";

    if (pid == 0) {
        execv("./client_5", (char *[]){"./client_5", NULL});
    }

    if (pid){
        int fifo = open(myfifo, O_WRONLY);
        while (running) {
            int r = rand() % 100;
            printf("Sending random number: %d\n", r);
            write(fifo, &r, sizeof(r));
            sleep(1);
        }
        close(fifo);
        printf("Server OFF \n");
    }

    return EXIT_SUCCESS;
}