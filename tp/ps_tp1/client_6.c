/*
 * Cursus CentraleSupélec - Dominante Informatique et numérique
 * 3IF1020 - Programmation système - TP n°1
 *
 * client_6.c
 * cc -o client_6 client_6.c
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
// For Server
#include <arpa/inet.h>
#define PORT 8080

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

    // Thanks for the help of "https://www.geeksforgeeks.org/socket-programming-cc/"

    // Création du socket
    int client = socket(AF_INET, SOCK_STREAM, 0);
    if (client == -1) {
        perror("Client: Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Préparation de l'adresse du serveur
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // Adresse de loopback (localhost)
    server_addr.sin_port = htons(8080); // Port 8080

    // Connexion au serveur
    if (connect(client, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("Client: Connection to server failed");
        close(client);
        exit(EXIT_FAILURE);
    }

    printf("Connected to the server!\n");

    while (running) {
        int r;
        ssize_t bytes = read(client, &r, sizeof(r));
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

    close(client);

    return EXIT_SUCCESS;
}
