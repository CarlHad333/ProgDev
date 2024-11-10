/*
 * Cursus CentraleSupélec - Dominante Informatique et numérique
 * 3IF1020 - Programmations système - TP n°2
 *
 * Producer.cpp
 * c++ -std=c++20 Producer.cpp -o Producer -lpthread -lrt
 */

#include <iostream>
#include <thread>

#include <boost/interprocess/shared_memory_object.hpp>
#include <boost/interprocess/mapped_region.hpp>
#include <boost/interprocess/sync/named_semaphore.hpp>

#include "../Random.hpp"
#include "../ProdOrCons.hpp"

#include "MessageBox.hpp"

/*
 * Producteur de messages
 */
class Producer : public ProdOrCons< MessageBox > {
public:
    // Le constructeur de ProdOrCons sera utilisé comme constructeur de Producer
    using ProdOrCons::ProdOrCons;
 
    void operator()() override {
        for (int i = 0; i < nb_messages_; i++) {
            std::this_thread::sleep_for(std::chrono::duration<int, std::milli>(random_engine_()));
            int message = random_engine_();
            box_.put(message);
            std::cout << "Producer posted this message : " << message << " \n";
        }
    }
};


int main()
{
    using namespace boost::interprocess;

    // Remove existing resources from previous runs
    shared_memory_object::remove("shared_memory");
    named_semaphore::remove("messagebox_available");

    // Creation du sémaphore et de la mémoire partagée
    shared_memory_object shm(create_only, "shared_memory", read_write);
    shm.truncate(sizeof(MessageBox));
    mapped_region region(shm, read_write);
    // Ouverture de la boite à lettre
    MessageBox *message_box{ new( region.get_address() ) MessageBox()};

    named_semaphore semaphore(create_only, "messagebox_available", 0);

    semaphore.post();

    // Execution du code Producer
    Random generator(50);
    Producer prod(1, *message_box, generator, 20);
    prod();

    // Clean up after execution
    named_semaphore::remove("messagebox_available");
    shared_memory_object::remove("shared_memory");
    
    return 0;
}

