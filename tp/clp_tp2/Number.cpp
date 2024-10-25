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

void Number::destroy_number(Digit* first_) {
    if (first_ != nullptr) {
        destroy_number(first_->next_);
        delete first_;
    }
}

