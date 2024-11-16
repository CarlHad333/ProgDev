/*
 * Cursus CentraleSupélec - Dominante Informatique et numérique
 * 3IF1020 - Concepts des langages de programmation - TP n°3
 *
 * Expression.hpp
 */


/*
L'intéret d'avoir une Super-classe Operation est :
- Permet d'écrire du code commun pour toutes les opérations d'addition et de multiplication ou autres
- Permet de manipuler des opérations de manière uniforme (polymorphisme)
- Facilite l'ajout futur d'autres operation (Bonne conception et optimisation de temps)
  Ils peuvent avoir une même fonction comme afficher() pour afficher la réponse.
*/


#ifndef EXPRESSION_HPP_INCLUDED
#define EXPRESSION_HPP_INCLUDED

#include <iostream>
#include <string>
#include <utility>

class Expression {
public:
    Expression();
    virtual Expression *copy() const = 0;
    virtual ~Expression();

private:
};

class Nombre : public Expression
{
public:
    Nombre(int valeur)
    {
        this->valeur_ = valeur;
    };
    ~Nombre(){};
    Nombre *copy() const override { return new Nombre{valeur_}; };

private:
    int valeur_;
};


class Variable : public Expression
{
public:
    Variable(std::string var)
    {
        this->var_ = var;
    };
    ~Variable(){};
    Variable *copy() const override { return new Variable{var_}; };

private:
    std::string var_;
};

#endif


