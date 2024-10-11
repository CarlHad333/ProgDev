/*
 * Cursus CentraleSupélec - Dominante Informatique et numérique
 * 3IF1020 - Concepts des langages de programmation - TP n°1
 *
 * listes.cpp
 */

#include <iostream>
#include <forward_list>
#include <functional>
#include <limits>

#include <cstdlib>
#include <ctime>

using int_list_t = std::forward_list< int >;

int_list_t random_list(){
    int listsize = rand() % 11;
    int_list_t list;
    for (int i = 0; i < listsize; i++){
        list.push_front(rand() % 100);
    }
    return list;
}

void print_list(const int_list_t &list){
    std::cout << "( ";
    for (auto i : list){
        std::cout << i << " ";
    }
    std::cout << ")\n";
}

void test_21(){
    std::cout << "*** test_21 ***\n";
    print_list(random_list());
}

int main()
{
    std::srand( std::time( nullptr ));
    test_21();
    return 0;
}

