/*
 * Cursus CentraleSupélec - Dominante Informatique et numérique
 * 3IF1020 - Concepts des langages de programmation - TP n°3
 *
 * Expression.hpp
 */

/*
L'intéret d'avoir une Super-classe Operation est :
- Permet d'écrire du code commun pour toutes les opérations
- Permet de manipuler des opérations de manière uniforme (polymorphisme)
- Facilite l'ajout futur d'autres operation (Bonne conception et optimisation de temps)
  Ils peuvent avoir une même fonction comme afficher() pour afficher la réponse.
*/



#ifndef EXPRESSION_HPP_INCLUDED
#define EXPRESSION_HPP_INCLUDED

#include <iostream>
#include <ostream>
#include <string>
#include <utility>

class Expression {
public:
    Expression(){};
    Expression(const Expression&) = default;
    virtual std::ostream &print(std::ostream &out) const = 0;
    virtual ~Expression() = default;
    void operator=(const Expression&) = delete;

private:
};

inline std::ostream &operator<<(std::ostream &out, const Expression &exp) {
    exp.print(out);
    return out;
}

// Class for numerical values
class Nombre : public Expression {
public:
    // Constructors
    Nombre(double valeur) : valeur_(valeur) {};
    Nombre(const Nombre&) = default;
    void operator=(const Nombre&) = delete;
    ~Nombre() = default;

    std::ostream &print(std::ostream& out) const override;

private:
    double valeur_;
};

inline std::ostream &Nombre::print(std::ostream &out) const { return out << this->valeur_;}

class Variable : public Expression {
public:
    // Constructors
    Variable(std::string var) : var_(var) {};
    Variable(const Variable&) = default;
    void operator=(const Variable&) = delete;
    ~Variable() = default;

    std::ostream &print(std::ostream& out) const override;

private:
    std::string var_;
};

inline std::ostream &Variable::print(std::ostream &out) const {
    return out << this->var_;
}

#endif


