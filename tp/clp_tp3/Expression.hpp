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

/*
Fonction de dérivation d'une expression mathématique :
- Arguments : 
  1. L'expression à dériver, représentée par un objet (immuable).
  2. La variable par rapport à laquelle la dérivation est effectuée.
- Type de retour : une nouvelle instance représentant l'expression dérivée.
- Comportement : l'expression d'entrée n'est jamais modifiée. Une nouvelle instance est créée pour représenter
  l'expression dérivée, garantissant que l'état de l'objet initial reste inchangé.
- Allocation : la création de la nouvelle instance peut impliquer une allocation dynamique
  pour stocker l'expression résultante.
*/

#ifndef EXPRESSION_HPP_INCLUDED
#define EXPRESSION_HPP_INCLUDED

#include <iostream>
#include <ostream>
#include <string>
#include <utility>

static int instances_created_ = 0;
static int instances_destroyed_ = 0;

class Expression {
public:
    Expression(){ ++instances_created_; };
    Expression(const Expression&) = default;
    virtual std::ostream &print(std::ostream &out) const = 0;
    virtual ~Expression() { ++instances_destroyed_; };
    virtual Expression *derive(std::string var) const = 0;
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
    Expression *derive(std::string var) const override { return new Nombre{0}; };  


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
    Expression *derive(std::string var) const override {
        if (var_ == var) {
            return new Nombre{1};
        }
        return new Nombre{0};
    };

    std::ostream &print(std::ostream& out) const override;

private:
    std::string var_;
};

inline std::ostream &Variable::print(std::ostream &out) const {
    return out << this->var_;
}

/*
 * Classe Operation
 * Représentation : chaque opérateur a deux opérandes (gauche et droite), stockés comme pointeurs (polymorphisme).
 * Constructeur : reçoit deux pointeurs vers les opérandes.
 * Gestion des arguments : l'opération s'approprie les opérandes et libère leur mémoire dans son destructeur.
 * Allocation mémoire : les opérandes doivent être alloués dynamiquement avant de créer l'opération.
 * Constructeur de copie : supprimé pour éviter des problèmes de gestion mémoire.
 * Méthode principale : les sous-classes redéfinissent `derive` pour appliquer la dérivation à leur opérateur.
 */

class Operation : public Expression {
public:
    Operation(Expression *left, Expression *right) : Expression(), op_left_(left), op_right_(right) {}
    ~Operation() override {
        delete op_left_;
        delete op_right_;
    };
    Operation(const Operation&) = delete;
    Operation& operator=(const Operation&) = delete;
    

protected:
    Expression *op_left_;
    Expression *op_right_;

private:
};


#endif


