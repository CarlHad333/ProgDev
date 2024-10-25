/*
 * Cursus CentraleSupélec - Dominante Informatique et numérique
 * 3IF1020 - Concepts des langages de programmation - TP n°2
 *
 * Number.cpp
 */

#include "Number.hpp"
#include <stdexcept>
#include <iostream>

Number::Number(unsigned long l) : first_(nullptr) {
    first_ = build_number(l);
}

Number::Number(const Number& n) : first_(nullptr) {
    first_ = copy_number(n.first_);
}

Number::~Number() {
    destroy_number(first_);
}

void Number::print(std::ostream& out) const {
    print_recursive(first_, out);
}

void Number::print_recursive(const Digit* first_, std::ostream& out) const {
    if (first_ != nullptr) {
        print_recursive(first_->next_, out);
        out << first_->digit_;
    }
}

Number::Digit* Number::build_number(unsigned long l) {
    Digit* first_{ new Digit{ static_cast<DigitType>(l % number_base), nullptr }};
    if (l >= number_base) {
        first_->next_ = build_number(l / number_base);
    }
    return first_;
}

Number::Digit* Number::copy_number(const Digit* other) {
    if (other == nullptr) return nullptr;
    Digit* new_digit = new Digit{ other->digit_, copy_number(other->next_) };
    return new_digit;
}

void Number::add(unsigned int i) {
    add_number(first_, i);
}

void Number::add_number(Digit* first_, unsigned int i, unsigned long carry) {
    if (first_ == nullptr) return;
    unsigned long add{ first_->digit_ + i + carry };
    first_->digit_ = add % number_base;
    if (first_->next_ != nullptr) {
        add_number(first_->next_, 0, add / number_base);
    } else if (add >= number_base) {
        first_->next_ = build_number(add / number_base);
    }
}

void Number::multiply(unsigned int i) {
    multiply_number(first_, i);
}

void Number::multiply_number(Digit* first_, unsigned int i, unsigned long carry) {
    if (first_ == nullptr) return;
    unsigned long mul{ first_->digit_ * i + carry };
    first_->digit_ = mul % number_base;
    if (first_->next_ != nullptr) {
        multiply_number(first_->next_, i, mul / number_base);
    } else if (mul >= number_base) {
        first_->next_ = build_number(mul / number_base);
    }
}

Number factorial(unsigned int i) {
    if (i <= 1) return Number(1);
    Number result(i);
    while (--i > 0) {
        result.multiply(i);
    }
    return result;
}

void Number::destroy_number(Digit* first_) {
    if (first_ != nullptr) {
        destroy_number(first_->next_);
        delete first_;
    }
}

Number& Number::operator=(const Number& n) {
    if (this != &n) {
        Number tmp{ n };
        swap(tmp);
    }
    return *this;
}

void Number::swap(Number& n) {
    using std::swap;
    swap(first_, n.first_);
}

std::istream & operator>>( std::istream & in, Number & n )
{
    // TODO
    return in;
}
