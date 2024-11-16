/*
 * Cursus CentraleSupélec - Dominante Informatique et numérique
 * 3IF1020 - Concepts des langages de programmation - TP n°3
 *
 * SmartExpression.hpp
 */

#ifndef SMART_EXPRESSION_HPP_INCLUDED
#define SMART_EXPRESSION_HPP_INCLUDED

#include <iostream>
#include <string>
#include <utility>
#include <memory>

static int instances_created_ = 0;
static int instances_destroyed_ = 0;

class SmartExpression : public std::enable_shared_from_this<SmartExpression> {
public:
    SmartExpression() {
        ++instances_created_;
    }

    SmartExpression(const SmartExpression&) { ++instances_created_;};

    virtual ~SmartExpression() {
        ++instances_destroyed_;
    };

    // Méthodes virtuelles pures
    virtual void print(std::ostream &out) const = 0;
    virtual std::shared_ptr<SmartExpression> derive(const std::string &var) const = 0;
    virtual std::shared_ptr<SmartExpression> simplify() const = 0;
    virtual bool isValeurZero() const = 0;
    virtual bool isValeurUn() const = 0;

    // Pour l'impression globale
    friend std::ostream &operator<<(std::ostream &out, const SmartExpression &exp) {
        exp.print(out);
        return out;
    }
};


// Classe pour les nombres
class Nombre : public SmartExpression {
public:
    explicit Nombre(double valeur) : valeur_(valeur) {}
    ~Nombre() override = default;

    void print(std::ostream &out) const override { out << valeur_; }

    std::shared_ptr<SmartExpression> derive(const std::string &) const override {
        return zero();
    }

    std::shared_ptr<SmartExpression> simplify() const override { return std::make_shared<Nombre>(*this); }

    bool isValeurZero() const override { return valeur_ == 0; }
    bool isValeurUn() const override { return valeur_ == 1; }

    static std::shared_ptr<Nombre> zero() {
        static auto instance = std::make_shared<Nombre>(0);
        return instance;
    }

    static std::shared_ptr<Nombre> un() {
        static auto instance = std::make_shared<Nombre>(1);
        return instance;
    }

private:
    double valeur_;
};

// Classe pour les variables
class Variable : public SmartExpression {
public:
    explicit Variable(const std::string &var) : var_(var) {}
    ~Variable() override = default;

    void print(std::ostream &out) const override { out << var_; }

    std::shared_ptr<SmartExpression> derive(const std::string &var) const override {
        return var_ == var ? Nombre::un() : Nombre::zero();
    }

    std::shared_ptr<SmartExpression> simplify() const override {
        // Une variable ne peut pas être simplifiée davantage.
        return std::make_shared<Variable>(*this);
    }

    bool isValeurZero() const override { return false; }
    bool isValeurUn() const override { return false; }

private:
    std::string var_;
};

// Classe pour les opérations (addition/multiplication)
class Operation : public SmartExpression {
public:
    Operation(std::shared_ptr<SmartExpression> left, std::shared_ptr<SmartExpression> right)
        : op_left_(std::move(left)), op_right_(std::move(right)) {}

    ~Operation() override {};

    bool isValeurZero() const override { return false; }
    bool isValeurUn() const override { return false; }

protected:
    std::shared_ptr<SmartExpression> op_left_;
    std::shared_ptr<SmartExpression> op_right_;
};

// Addition
class Addition : public Operation {
public:
    using Operation::Operation;

    virtual void print(std::ostream &out) const override {
        out << "(";
        op_left_->print(out);
        out << " + ";
        op_right_->print(out);
        out << ")";
    }

    std::shared_ptr<SmartExpression> derive(const std::string &var) const override {
        return std::make_shared<Addition>(op_left_->derive(var), op_right_->derive(var));
    }

    std::shared_ptr<SmartExpression> simplify() const override {
        auto simplified_left = op_left_->simplify();
        auto simplified_right = op_right_->simplify();

        if (simplified_left->isValeurZero()) return simplified_right;
        if (simplified_right->isValeurZero()) return simplified_left;

        return std::make_shared<Addition>(simplified_left, simplified_right);
    }
};

// Multiplication
class Multiplication : public Operation {
public:
    using Operation::Operation;

    virtual void print(std::ostream &out) const override {
        out << "(";
        op_left_->print(out);
        out << " * ";
        op_right_->print(out);
        out << ")";
    }

    std::shared_ptr<SmartExpression> derive(const std::string &var) const override {
        auto gprime = op_left_->derive(var);
        auto dprime = op_right_->derive(var);

        return std::make_shared<Addition>(
            std::make_shared<Multiplication>(gprime, op_right_),
            std::make_shared<Multiplication>(op_left_, dprime));
    }

    std::shared_ptr<SmartExpression> simplify() const override {
        auto simplified_left = op_left_->simplify();
        auto simplified_right = op_right_->simplify();

        if (simplified_left->isValeurUn()) return simplified_right;
        if (simplified_right->isValeurUn()) return simplified_left;

        return std::make_shared<Multiplication>(simplified_left, simplified_right);
    }
};

#endif