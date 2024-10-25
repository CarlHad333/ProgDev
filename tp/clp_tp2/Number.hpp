/*
 * Cursus CentraleSupélec - Dominante Informatique et numérique
 * 3IF1020 - Concepts des langages de programmation - TP n°2
 *
 * Number.hpp
 */

#ifndef NUMBER_HPP_INCLUDED
#define NUMBER_HPP_INCLUDED

#include <iostream>
#include <string>

class Number {
public:
    // Constructeurs
    Number(unsigned long l);
    Number(const Number& n);
    Number(std::string s);
    Number(Number&& n);

    // Destructeur
    ~Number();

    // Affichage
    void print(std::ostream& out) const;

    // Méthodes de manipulation
    void swap(Number& n);
    void add(unsigned int i);
    void multiply(unsigned int i);

    // Opérateur d'affectation
    Number& operator=(const Number& n);
    Number operator*(unsigned int i) const;
    Number operator+(unsigned int i) const;
    Number& operator*=(unsigned int i);
    Number& operator+=(unsigned int i);

private:
    using DigitType = unsigned int;
    static const DigitType number_base{10u};

    struct Digit {
        DigitType digit_;
        Digit* next_;
    };
    Digit* first_;

    // Méthodes internes
    void print_recursive(const Digit* first_, std::ostream& out) const;
    Digit* build_number(unsigned long l);
    Digit* build_string_number(const std::string& s, size_t index = 0);
    void destroy_number(Digit* first_);
    Digit* copy_number(const Digit* other);
    void add_number(Digit* first_, unsigned int i, unsigned long carry = 0);
    void multiply_number(Digit* first_, unsigned int i, unsigned long carry = 0);
};


Number factorial(unsigned int i);

std::istream& operator>>( std::istream & in, Number & n );

inline std::ostream& operator<<(std::ostream& out, const Number& n)
{
    n.print( out );
    return out;
}

#endif
