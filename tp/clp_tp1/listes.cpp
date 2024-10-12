/*
 * Cursus CentraleSupélec - Dominante Informatique et numérique
 * 3IF1020 - Concepts des langages de programmation - TP n°1
 *
 * listes.cpp
 */

#include <algorithm>
#include <climits>
#include <cstdio>
#include <iostream>
#include <forward_list>
#include <functional>
#include <iterator>

#include <cstdlib>
#include <ctime>

using int_list_t = std::forward_list< int >;
using int_list_iter_t = int_list_t::const_iterator;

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

int reduce(const int_list_t &list, int n, std::function<int(int,int)> f){
    int val = n;
    if (list.empty()){
        return 0;
    }
    for (auto i : list){
        val = f(val,i);
    }
    return val;
}

void test_25(){
    std::cout << "*** test_25 ***\n";
    int_list_t randomlist = random_list();
    print_list(randomlist);
    printf("Plus Grand : %d\n", reduce(randomlist, INT_MIN, [](int n1,int n2) -> int{return std::max(n1,n2);}));
    printf("Plus Petit : %d\n", reduce(randomlist, INT_MAX, [](int n1,int n2) -> int{return std::min(n1,n2);}));
}

int fold_left_aux(int_list_iter_t it, int_list_iter_t it_fin,int n, std::function<int(int,int)> f){
    int val = n;
    if (it == it_fin){
        return n;
    }
    return fold_left_aux(std::next(it), it_fin, f(n, *it), f);
}

int fold_left(const int_list_t &list, int n, std::function<int(int,int)> f){
    if (list.empty()){
        return 0;
    }
    return fold_left_aux(list.begin(),list.end(), n, f);
}

void test_31() {
    std::cout << "*** test_31 ***\n";
    int_list_t randomlist = random_list();
    print_list(randomlist);
    printf("Plus Grand : %d\n", fold_left(randomlist, INT_MIN, [](int n1,int n2) -> int{return std::max(n1,n2);}));
    printf("Plus Petit : %d\n", fold_left(randomlist, INT_MAX, [](int n1,int n2) -> int{return std::min(n1,n2);}));
}

int_list_t map_aux(int_list_iter_t it, int_list_iter_t it_fin, std::function<int(int)> f){
    if (it == it_fin){
        return int_list_t();
    }

    int_list_t result;
    result.push_front(f(*it)); 
    int_list_t tail = map_aux(std::next(it), it_fin, f);

    result.insert_after(result.before_begin(), tail.begin(), tail.end());

    return result;
}

int_list_t map(const int_list_t &list, std::function<int(int)> f){
    return map_aux(list.begin(),list.end(),f);
}

int_list_t filter_aux(int_list_iter_t it, int_list_iter_t it_fin, std::function<int(int)> f){
    if (it == it_fin){
        return int_list_t();
    }
    
    int_list_t result;
    if (f(*it)){
        result.push_front(*it);
    }
    int_list_t tail = filter_aux(std::next(it), it_fin, f); 

    result.insert_after(result.before_begin(), tail.begin(), tail.end());

    return result;
}

int_list_t filter(const int_list_t &list, std::function<bool(int)> f){
    return filter_aux(list.begin(),list.end(),f);
}

void test_32(){
    std::cout << "*** test_32 ***\n";
    int_list_t list = random_list();
    print_list(list);
    int randomnumber = rand() % 5 + 1;
    printf("Random Number : %d\n",randomnumber);
    int_list_t mappedlist = map(list,[randomnumber](int n1) -> int {return n1*randomnumber;});
    print_list(mappedlist);
    int_list_t filteredlist = filter(mappedlist, [](int n1) -> int {return n1 % 2 == 0;});
    print_list(filteredlist);
}

void test_41(){
    std::cout << "*** test_41 ***\n";
    int_list_t list = random_list();
    print_list(list);
    int randomnumber = rand() % 5 + 1;
    printf("Random Number : %d\n",randomnumber);
    std::multiplies<int> mul_int;
    int_list_t mappedlist = map(list,[randomnumber, &mul_int](int a) -> int {return mul_int(randomnumber, a);});
    print_list(mappedlist);
    int_list_t filteredlist = filter(mappedlist, [](int n1) -> int {return n1 % 2 == 0;});
    print_list(filteredlist);
}

int fold_right_aux(int_list_iter_t it, int_list_iter_t it_fin,int n, std::function<int(int,int)> f){
    int val = n;
    if (it == it_fin){
        return val;
    }
    int res = fold_right_aux(std::next(it),it_fin, n, f);
    return f(*it, res);
}

int fold_right(const int_list_t &list, int n, std::function<int(int,int)> f){
    if (list.empty()){
        return 0;
    }
    return fold_right_aux(list.begin(),list.end(), n, f);
}

void test_42(){
    std::cout << "*** test_42 ***\n";
    int_list_t randomlist = random_list();
    print_list(randomlist);
    printf("Soustraction Right : %d\n", fold_right(randomlist, 0, [](int n1, int n2) -> int {return n1-n2;}));
    printf("Soustraction Left : %d\n", fold_left(randomlist, 0, [](int n1, int n2) -> int {return n1-n2;}));    
    printf("Plus Grand Right : %d\n", fold_right(randomlist, INT_MIN, [](int n1,int n2) -> int{return std::max(n1,n2);}));
    printf("Plus Grand Left : %d\n", fold_left(randomlist, INT_MIN, [](int n1,int n2) -> int{return std::max(n1,n2);}));
    printf("Plus Petit Right : %d\n", fold_right(randomlist, INT_MAX, [](int n1,int n2) -> int{return std::min(n1,n2);}));
    printf("Plus Petit Left : %d\n", fold_left(randomlist, INT_MAX, [](int n1,int n2) -> int{return std::min(n1,n2);}));

}

int main()
{
    std::srand( std::time( nullptr ));
    test_21();
    test_22();
    test_23();
    test_24();
    test_25();
    test_31();
    test_32();
    test_41();
    test_42();
    return 0;
}


// Basically we can see that in the final question 4.2 that fold_left and fold_right
// give the same answer for the biggest number and the lowest number.
// En revanche, la valeur de soustraction ne doit pas être la même.
// Exemple : 
/*
fold_left(-, 0, {1, 2, 3, 4}) = (((0 - 1) - 2) - 3) - 4
                          = -1 - 2 - 3 - 4
                          = -10

fold_right(-, 0, {1, 2, 3, 4}) = 1 - (2 - (3 - (4 - 0)))
                               = 1 - (2 - (3 - 4))
                               = 1 - (2 - (-1))
                               = 1 - 3
                               = -2

Alors on peut conclure que fold_left() et fold_right() ne donnent pas toujours le même résultat pour une même fonction utilisée pour faire la réduction.
*/