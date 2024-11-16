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
#include <sstream>

static int instances_created_ = 0;
static int instances_destroyed_ = 0;

class Expression {
public:
    Expression(){ ++instances_created_; };
    Expression(const Expression&) { ++ instances_created_; };
    virtual std::ostream &print(std::ostream &out) const = 0;
    virtual ~Expression() { ++instances_destroyed_; };
    virtual Expression *derive(std::string var) const = 0;
    void operator=(const Expression&) = delete;
    virtual Expression* clone() const = 0;
    virtual Expression* simplify() const { return clone(); }
    virtual bool isValeurZero() const = 0;
    virtual bool isValeurUn() const = 0;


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
    virtual Nombre* clone() const override { return new Nombre(*this); };
    ~Nombre() override = default;
    Expression *derive(std::string var) const override { return new Nombre{0}; };  
    Expression* simplify() const override { return clone(); }

    std::ostream &print(std::ostream& out) const override;


    bool isValeurZero() const override {
        return valeur_ == 0;
    }

    bool isValeurUn() const override {
        return valeur_ == 1;
    }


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
    virtual Variable* clone() const override { return new Variable(*this); };
    ~Variable() override = default;
    Expression *derive(std::string var) const override {
        if (var_ == var) {
            return new Nombre{1};
        }
        return new Nombre{0};
    };

    std::ostream &print(std::ostream& out) const override;

    bool isValeurZero() const override { return false;};
    bool isValeurUn() const override { return false;};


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
    Operation(Expression *left, Expression *right) : Expression(), op_left_(left->clone()), op_right_(right->clone()) {}
    ~Operation() override {
        delete op_left_;
        delete op_right_;
    };
    Operation(const Operation& other) : op_left_(other.op_left_->clone()), op_right_(other.op_right_->clone()) {};
    Operation& operator=(const Operation&) = delete;
    virtual std::ostream &print(std::ostream &out) const override = 0;
    virtual Expression *derive(std::string var) const override = 0;
    virtual Expression* simplify() const override = 0;

    bool isValeurZero() const override { return false;};
    bool isValeurUn() const override { return false;};

protected:
    Expression *op_left_;
    Expression *op_right_;

private:
};

inline std::ostream &operator<<(std::ostream &out, const Operation &op)
{
    op.print(out);
    return out;
}


class Addition : public Operation {
public:
    Addition(Expression* gauche, Expression* droite) : Operation{gauche, droite} {};
    virtual Addition* clone() const override { return new Addition(*this); };

    Expression* derive(std::string var) const override {
        Expression* gprime = op_left_->derive(var);
        Expression* dprime = op_right_->derive(var);
        Expression* result = new Addition(gprime, dprime);
        delete gprime;
        delete dprime;
        return result;
    };

    std::ostream &print(std::ostream &out) const override;

        Expression* simplify() const override {
        Expression* simplified_left = op_left_->simplify();
        Expression* simplified_right = op_right_->simplify();

        if (auto left_num = simplified_left) {
            if (left_num->isValeurZero()) {
                delete simplified_left;
                return simplified_right;
            }
        }

        if (auto right_num = simplified_right) {
            if (right_num->isValeurZero()) {
                delete simplified_right;
                return simplified_left;
            }
        }

        Expression* result = new Addition(simplified_left, simplified_right);
        delete simplified_left;
        delete simplified_right;
        return result;


    };
};


inline std::ostream &Addition::print(std::ostream &out) const {
    out << "(";
    op_left_->print(out);
    out << " + ";
    op_right_->print(out);
    out << ")";
    return out;
};

class Multiplication: public Operation {
public:
    Multiplication(Expression* gauche, Expression* droite) : Operation{gauche, droite} {};
    virtual Multiplication* clone() const override { return new Multiplication(*this); };

    Expression* derive(std::string var) const override {
        Expression* gprime = op_left_->derive(var);
        Expression* dprime = op_right_->derive(var);
        Multiplication g(gprime, op_right_);
        Multiplication d(op_left_, dprime);
        Expression* result = new Addition(&g ,&d);
        delete gprime;
        delete dprime;
        return result;
    };

    std::ostream &print(std::ostream &out) const override;
    Expression* simplify() const override {
        Expression* simplified_left = op_left_->simplify();
        Expression* simplified_right = op_right_->simplify();
        if (Nombre* nombreObject = dynamic_cast<Nombre*>(simplified_left)) {
            if (nombreObject->isValeurUn()) {
            delete simplified_left;
            return simplified_right;
        }
        }

        if (Nombre* nombreObject2 = dynamic_cast<Nombre*>(simplified_right)) {
            if (nombreObject2->isValeurUn()) {
            delete simplified_right;
            return simplified_left;
        }
        }
        Expression* result = new Multiplication(simplified_left, simplified_right);
        delete simplified_left;
        delete simplified_right;
        return result;

    };
};

inline std::ostream &Multiplication::print(std::ostream &out) const {
    out << "(";
    op_left_->print(out);
    out << " * ";
    op_right_->print(out);
    out << ")";
    return out;
};

#endif


