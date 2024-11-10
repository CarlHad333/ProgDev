/*
 * Cursus CentraleSupélec - Dominante Informatique et numérique
 * 3IF1020 - Programmations système - TP n°2
 *
 * Consumer.hpp
 */

#pragma once

#include <iostream>
#include <thread>

#include "../ProdOrCons.hpp"
 
#include "osyncstream.hpp"
#include "MessageBox.hpp"


/*
 * Consommateur de messages
 */
class Consumer : public ProdOrCons< MessageBox > {
public:
    // Le constructeur de ProdOrCons sera utilisé comme constructeur de Consumer
    using ProdOrCons::ProdOrCons;
 
    void operator()() override {
        for (int i = 0; i < nb_messages_; ++i) {
            // Attente aléatoire
            std::this_thread::sleep_for(std::chrono::milliseconds(rand() % 100));
            int message = box_.get();
            if (message < 0) {
                osyncstream(std::cerr) << "Consumer " << this->name_ << " error: received negative message " << message << "\n";
            } else {
                osyncstream(std::cout) << "Consumer " << this->name_ << " got message " << message << "\n";
            }
            
        // TODO :
        // - Retirer de box_ nb_messages_ entiers avec attente aléatoire avant
        //   chaque retrait.
        // - Afficher des messages entre chaque étape pour suivre l'avancement.
        // - Afficher un message d'erreur si un nombre négatif est extrait.
        }
    }
};

