/*
 * Cursus CentraleSupélec - Dominante Informatique et numérique
 * 3IF1020 - Programmations système - TP n°2
 *
 * Consumer.cpp
 * c++ -std=c++20 Consumer.cpp -o Consumer -lpthread -lrt
 */

#include <boost/interprocess/creation_tags.hpp>
#include <boost/interprocess/errors.hpp>
#include <boost/interprocess/exceptions.hpp>
#include <chrono>
#include <iostream>
#include <thread>

#include <boost/interprocess/shared_memory_object.hpp>
#include <boost/interprocess/mapped_region.hpp>
#include <boost/interprocess/sync/named_semaphore.hpp>

#include "../Random.hpp"
#include "../ProdOrCons.hpp"

#include "MessageBox.hpp"

/*
 * Consommateur de messages
 */
class Consumer : public ProdOrCons< MessageBox > {
public:
    // Le constructeur de ProdOrCons sera utilisé comme constructeur de Consumer
    using ProdOrCons::ProdOrCons;
 
    void operator()() override {
        for (int i = 0; i < nb_messages_; i++) {
            std::this_thread::sleep_for(std::chrono::duration<int, std::milli>(random_engine_()));
            int message = box_.get();
            if (message < 0)
                std::cout << "Consumer : Error Negative Number\n";
            else
                std::cout << "Consumer recieved : " << message << " \n";
        }
    }

};


int main()
{
    using namespace boost::interprocess;

    bool sem_available = false;
    while (!sem_available) {
        try {
            named_semaphore semaphore(open_only, "messagebox_available");
            semaphore.wait();
            sem_available = true;
        } catch (const interprocess_exception& e) {
            if (e.get_error_code() == boost::interprocess::not_found_error) {
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
            } else {
                throw;
            }
        }
    }
    
    // Ouverture de la mémoire partagée
    shared_memory_object shm(open_only, "shared_memory", read_write);
    mapped_region region(shm, read_write);
    // Ouverture de la boite à lettre
    MessageBox *message_box = static_cast<MessageBox*>(region.get_address());

    // Execution du code Consumer
    Random generator(50);
    Consumer cons(2, *message_box, generator, 20);
    cons();
    
    return 0;
}

