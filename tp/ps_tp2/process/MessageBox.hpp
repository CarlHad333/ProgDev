/*
 * Cursus CentraleSupélec - Dominante Informatique et numérique
 * 3IF1020 - Programmations système - TP n°2
 *
 * MessageBox.hpp
 */

#pragma once

#include <array>
#include <algorithm>

#include <boost/interprocess/sync/scoped_lock.hpp>
#include <boost/interprocess/sync/interprocess_mutex.hpp>
#include <boost/interprocess/sync/interprocess_condition.hpp>

#include <boost/interprocess/allocators/allocator.hpp>
#include <boost/interprocess/managed_shared_memory.hpp>

#include "../BasicMessageBox.hpp"

/*
 * FIFO d'echange de messages entre producteurs et consommateurs
 * Version pour synchronisation entre processus
 */
class MessageBox : public BasicMessageBox {
public:

    void put(int message) {
        boost::interprocess::scoped_lock<boost::interprocess::interprocess_mutex> lock(mutex);
        not_full.wait(lock, [this] { return nb_messages < box_size_;});
        basic_put(message);
        nb_messages = nb_messages + 1;
        not_empty.notify_one();
    }
 
    int get() {
        boost::interprocess::scoped_lock<boost::interprocess::interprocess_mutex> lock(mutex);
        not_empty.wait(lock, [this] { return nb_messages > 0;});
        int message = basic_get();
        nb_messages = nb_messages - 1;
        not_full.notify_one();
        return message;
    }

private:
    boost::interprocess::interprocess_mutex mutex;
    boost::interprocess::interprocess_condition not_full;
    boost::interprocess::interprocess_condition not_empty;
    unsigned int nb_messages = 0;
};
 
