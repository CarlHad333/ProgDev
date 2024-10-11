/*
 * Cursus CentraleSupélec - Dominante Informatique et numérique
 * 3IF1020 - Concepts des langages de programmation - TP n°1
 *
 * listes.cpp
 */

#include <cstdio>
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

int_list_t map_iter(const int_list_t &list, std::function<int(int)> f){
    int_list_t listmapped;
    for (auto i : list) {
        listmapped.push_front(f(i));
    }
    return listmapped;
}

void test_22(){
    std::cout << "*** test_22 ***\n";
    int_list_t list = random_list();
    print_list(list);
    int_list_t mappedlist = map_iter(list,[](int n1) -> int {return n1*3;});
    print_list(mappedlist);
}

int_list_t filter_iter(const int_list_t &list, std::function<bool(int)> f){
    int_list_t filteredlist;
    for (auto i : list){
        if (f(i)) {
        filteredlist.push_front(i);
        }
    }
    return filteredlist;
}

void test_23(){
    std::cout << "*** test_23 ***\n";
    int_list_t list = random_list();
    print_list(list);
    int_list_t mappedlist = map_iter(list,[](int n1) -> int {return n1*3;});
    print_list(mappedlist);
    int_list_t filteredlist = filter_iter(mappedlist, [](int n1) -> int {return n1 % 2 == 0;});
    print_list(filteredlist);
}

void test_24(){
    std::cout << "*** test_24 ***\n";
    int_list_t list = random_list();
    print_list(list);
    int randomnumber = rand() % 5 + 1;
    printf("Random Number : %d\n",randomnumber);
    int_list_t mappedlist = map_iter(list,[randomnumber](int n1) -> int {return n1*randomnumber;});
    print_list(mappedlist);
    int_list_t filteredlist = filter_iter(mappedlist, [](int n1) -> int {return n1 % 2 == 0;});
    print_list(filteredlist);
}

int main()
{
    std::srand( std::time( nullptr ));
    test_21();
    test_22();
    test_23();
    test_24();
    return 0;
}

