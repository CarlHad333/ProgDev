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
    std::cout << "]";
}

int_tab_t test_11(){
    std::cout << "*** test_11 ***\n";
    const int_tab_t tab{ 1, -2, 3, -4, 5, -6 };
    print_tab(tab);
    return tab;
}

int main()
{
    int_tab_t tab = test_11();
    return 0;
}

