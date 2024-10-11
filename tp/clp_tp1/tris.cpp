/*
 * Cursus CentraleSupélec - Dominante Informatique et numérique
 * 3IF1020 - Concepts des langages de programmation - TP n°1
 *
 * tris.cpp
 */

#include <climits>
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
    std::cout << "*** test_12 ***\n";
    int_tab_t newtab(10);
    newtab = random_tab(newtab);
    print_tab(newtab);
    return newtab;
}

int_tab_t sort_tab_1(int_tab_t &vecteur) {
    int vecsize = vecteur.size();
    for (int i = 0; i < vecsize - 1; i++) {
        int minvalue = i;
        for (int j = i + 1; j < vecsize; j++) {
            if (vecteur[j] < vecteur[minvalue]) {
                minvalue = j;
            }
        }
        if (minvalue != i) {
            std::swap(vecteur[i], vecteur[minvalue]);
        }
    }    
    return vecteur;
}

int_tab_t test_13(){
    std::cout << "*** test_13 ***\n";
    int_tab_t tab13(10);
    int_tab_t randtab13 = random_tab(tab13);
    print_tab(randtab13);
    int_tab_t sorttab = sort_tab_1(randtab13);
    print_tab(sorttab);
    return sorttab;
}

bool less(int n1, int n2){
    return n1 < n2;
}

bool greater(int n1, int n2){
    return n1 > n2;
}

int_tab_t sort_tab_2(int_tab_t &vecteur, bool (*f)(int, int) ){
    int vecsize = vecteur.size();
    for (int i = 0; i < vecsize - 1; i++) {
        int minvalue = i;
        for (int j = i + 1; j < vecsize; j++) {
            if (f(vecteur[j],vecteur[minvalue])) {
                minvalue = j;
            }
        }
        if (minvalue != i) {
            std::swap(vecteur[i], vecteur[minvalue]);
        }
    }    
    return vecteur;
}

void test_14(){
    std::cout << "*** test_14 ***\n";
    int_tab_t tab14(10);
    int_tab_t randtab14 = random_tab(tab14);
    print_tab(randtab14);
    int_tab_t sorttabless = sort_tab_2(randtab14,less);
    print_tab(sorttabless);
    int_tab_t sorttabgreater = sort_tab_2(randtab14,greater);
    print_tab(sorttabgreater);
}

int_tab_t sort_tab_3(int_tab_t &vecteur, std::function<bool(int,int)> f){
    int vecsize = vecteur.size();
    for (int i = 0; i < vecsize - 1; i++) {
        int minvalue = i;
        for (int j = i + 1; j < vecsize; j++) {
            if (f(vecteur[j],vecteur[minvalue])) {
                minvalue = j;
            }
        }
        if (minvalue != i) {
            std::swap(vecteur[i], vecteur[minvalue]);
        }
    }    
    return vecteur;
}

void test_15(){
    std::cout << "*** test_15 ***\n";
    int_tab_t tab15(10);
    int_tab_t randtab15 = random_tab(tab15);
    print_tab(randtab15);
    int_tab_t sorttabless = sort_tab_3(randtab15,[](int n1, int n2) -> bool {return abs(n1) < abs(n2);});
    print_tab(sorttabless);
    int_tab_t sorttabgreater = sort_tab_3(randtab15,[](int n1, int n2) -> bool {return abs(n1) > abs(n2);});
    print_tab(sorttabgreater);
}

int main()
{
    std::srand( std::time( nullptr ));
    int_tab_t tab = test_11();
    int_tab_t randtab = test_12();
    int_tab_t sorttab = test_13();
    test_14();
    test_15();
    return 0;
}

