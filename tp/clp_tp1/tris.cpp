/*
 * Cursus CentraleSupélec - Dominante Informatique et numérique
 * 3IF1020 - Concepts des langages de programmation - TP n°1
 *
 * tris.cpp
 */

#include <iostream>
#include <vector>
#include <utility>
#include <functional>

#include <cstdlib>
#include <ctime>

using int_tab_t = std::vector<int>;

void print_tab(const int_tab_t &vecteur) {
    std::cout << "[ ";
    int vecsize = vecteur.size();
    for (int i = 0; i < vecsize; i++){
        std::cout << vecteur[i] << " ";
    }
    std::cout << "]\n";
}

int_tab_t test_11(){
    std::cout << "*** test_11 ***\n";
    const int_tab_t tab{ 1, -2, 3, -4, 5, -6 };
    print_tab(tab);
    return tab;
}

int_tab_t random_tab(int_tab_t &vecteur) {
    int vecsize = vecteur.size();
    for (int i = 0; i < vecsize; i++){
        vecteur[i] = (rand() % 21) - 10;
    }
    return vecteur;
}

int_tab_t test_12(){
    int_tab_t newtab(10);
    newtab = random_tab(newtab);
    print_tab(newtab);
    return newtab;
}

int main()
{
    std::srand( std::time( nullptr ));
    int_tab_t tab = test_11();
    int_tab_t randtab = test_12();
    return 0;
}

