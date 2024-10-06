/*
 * Cursus CentraleSupélec - Dominante Informatique et numérique
 * 3IF1020 - Programmation système - TP n°1
 *
 * server_6.c
 * cc -o server_6 server_6.c
 */


#include <netinet/in.h>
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
// For Socket
#include <arpa/inet.h>
#include <sys/socket.h>
#define PORT 8080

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

    // Thanks for the help of "https://www.geeksforgeeks.org/socket-programming-cc/"
    int server = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_ANY);
    address.sin_port = htons(8080); // Port 8080

    // Binding Socket to the port and address
    if (bind(server, (struct sockaddr*)&address, sizeof(address)) == -1) {
        perror("Server: Bind failed");
        close(server);
        exit(EXIT_FAILURE);
    }

    // Listening to any incoming channels
    if (listen(server, 1) == -1) {
        perror("Server: Listen failed");
        close(server);
        exit(EXIT_FAILURE);
    }

    printf("Server is waiting for a connection on port 8080 : \n");


    struct sockaddr_in client_address;
    socklen_t client_length = sizeof(client_address);
    int client = accept(server, (struct sockaddr*)&client_address, &client_length);
    if (client == -1) {
        perror("Client did not Accept");
        close(server);
        exit(EXIT_FAILURE);
    }

    printf("Client connected! \n");

    while (running) {
        int r = rand() % 100;
        printf("Sending random number: %d\n", r);
        write(client, &r, sizeof(r));
        sleep(1); // Attente de 1 sec
    }


    close(client);

    printf("Server OFF.\n");
    close(server);

    return EXIT_SUCCESS;
}