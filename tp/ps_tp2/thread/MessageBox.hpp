/*
 * Cursus CentraleSupélec - Dominante Informatique et numérique
 * 3IF1020 - Programmations système - TP n°2
 *
 * MessageBox.hpp
 */

#pragma once

#include <mutex>
#include <condition_variable>

#include "../BasicMessageBox.hpp"

/*
 * FIFO d'echange de messages entre producteurs et consommateurs
 * Version pour synchronisation entre threads
 */

class MessageBox : public BasicMessageBox {
public:
    void put(int message) {
        std::unique_lock<std::mutex> lock(mutex);
        condition_full.wait(lock, [this] { return count < box_size_; });
        basic_put(message);
        count = count + 1;
        condition_empty.notify_one();
    }
 
    int get() {
        std::unique_lock<std::mutex> lock(mutex);
        condition_empty.wait(lock, [this] { return count > 0; });
        int message = basic_get();
        count = count - 1;
        condition_full.notify_one();
        return message;
    }
private:
    std::mutex mutex;
    std::condition_variable condition_empty;
    std::condition_variable condition_full;
    int count = 0;
};
 

 
