/*
 * Cursus CentraleSupélec - Dominante Informatique et numérique
 * 3IF1020 - Programmations système - TP n°2
 *
 * Threads.cpp
 * c++ -std=c++20 Threads.cpp -o Threads -lpthread
 */

#include <iostream>
#include <thread>
 
 
#include "../Random.hpp"

#include "osyncstream.hpp"
#include "Producer.hpp"
#include "Consumer.hpp"
#include "MessageBox.hpp"
 
/*
 * Test avec 1 producteur et 1 consommateur
 */
void one_producer_one_consumer() {
    // TODO :
    // - Créer un générateur de nombres aléatoires
    Random random(10);
    
    // - Créer une boîte à lettres
    MessageBox box;

    // - Créer un producteur et un consommateur
    Producer producteur(1,box,random,20);
    Consumer consommateur(2,box,random,20);

    // - Créer les threads correspondants
    std::thread producteur_thread(producteur);
    std::thread consommateur_thread(consommateur);

    // - Attendre la fin des threads
    producteur_thread.join();
    consommateur_thread.join();
 
}

/*
 * Test avec plusieurs producteurs et consommateurs
 */
void several_producers_and_consumers() {
    // TODO :
    // - Créer un générateur de nombres aléatoires
    Random random(10);
    
    // - Créer une boîte à lettres
    MessageBox box;

    // - Créer les threads correspondants
    std::vector<std::thread> consommateur_threads;
    std::vector<std::thread> producteur_threads;

    // - Créer entre 10 et 20 consommateurs et 2 fois plus de producteurs
    // - Attendre la fin des threads
    int random_number = 10 + (std::rand() % 11);

    for (int i = 0; i < random_number; i++) {
        consommateur_threads.push_back(std::thread{Consumer{static_cast<unsigned int>((i+1)), box, random, 20}});
    }

    for (int i = 0; i < random_number * 2; i++) {
        producteur_threads.push_back(std::thread{Producer{static_cast<unsigned int>(i+random_number+1), box, random, 10}});
    }
    
    for (auto& thread : producteur_threads) {
        thread.join();
    }
    
    for (auto& thread : consommateur_threads) {
        thread.join();
    }
}

int main() {
    //one_producer_one_consumer();
    several_producers_and_consumers();
    return 0;
}

