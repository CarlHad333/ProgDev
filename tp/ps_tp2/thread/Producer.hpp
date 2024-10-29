/*
 * Cursus CentraleSupélec - Dominante Informatique et numérique
 * 3IF1020 - Programmations système - TP n°2
 *
 * Producer.hpp
 */

#pragma once

#include <iostream>
#include <thread>

#include "../ProdOrCons.hpp"
 
#include "osyncstream.hpp"
#include "MessageBox.hpp"

/*
 * Producteur de messages
 */
class Producer : public ProdOrCons< MessageBox > {
public:
    // Le constructeur de ProdOrCons peut être utilisé pour Producer
    using ProdOrCons::ProdOrCons;
 
    void operator()() override {
        for (int i = 0; i < nb_messages_; ++i) {
            // Attente aléatoire
            std::this_thread::sleep_for(std::chrono::milliseconds(rand() % 100));
            
            // Génération d'un entier positif aléatoire entre -10 et 90
            int message = (rand() % 100) - 10;
            
            {
                osyncstream(std::cout) << "Producer " << this->name_ << " putting message " << message << "\n";
            }
            
            box_.put(message);
            
            {
                osyncstream(std::cout) << "Producer " << this->name_ << " put message " << message << "\n";
            }
        }
        // TODO : 
        // - Déposer dans box_ nb_messages_ entiers positifs avec attente
        //   aléatoire avant chaque dépôt.
        // - Afficher des messages entre chaque étape pour suivre l'avancement.
    }
};
 
