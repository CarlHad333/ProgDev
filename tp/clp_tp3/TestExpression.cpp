/*
 * Cursus CentraleSupélec - Dominante Informatique et numérique
 * 3IF1020 - Concepts des langages de programmation - TP n°3
 *
 * TestExpression.cpp
 * c++ -std=c++20 -o TestExpression TestExpression.cpp Expression.cpp -lgtest -lpthread
 */

#include <sstream>
#include <utility>

#include <gtest/gtest.h>

#include "Expression.hpp"

void test_affichage(Expression *e , std::string expected){
    std::ostringstream os;
    os << *e;
    EXPECT_EQ( os.str(), expected );
}

TEST( TestExpression, TestNumber )
{
    Nombre n{ 333 };
    test_affichage(&n, "333");
}

TEST( TestExpression, TestVariable)
{
    Variable v{ "c" };
    test_affichage(&v, "c");
}

TEST( TestDerivation, TestDerivationNumber )
{
    Nombre n{ 32 };
    Expression *deriv = n.derive("c");
    test_affichage(deriv , "0");
    delete deriv; // Gérer manuellement à cause de new pour ne pas avoir des fuites de mémoire.
}

TEST( TestDerivation, TestDerivationVariable0 )
{
    Variable v{ "l" };
    Expression *deriv = v.derive("l");
    test_affichage(deriv , "1");
    delete deriv; // Gérer manuellement à cause de new pour ne pas avoir des fuites de mémoire.
}

TEST( TestDerivation, TestDerivationVariable1 )
{
    Variable v{ "x" };
    Expression *deriv = v.derive("y");
    test_affichage(deriv , "0");
    delete deriv; // Gérer manuellement à cause de new pour ne pas avoir des fuites de mémoire.
}

TEST( TestOperation, TestAddition )
{
    Variable v{ "a" };
    Nombre n{42};
    Addition a{  &v , &n  };
    test_affichage(&a , "(a + 42)");
}

TEST( TestOperation, TestDeriveAddition )
{
    Variable v{ "v" };
    Nombre n{42};
    Addition a{  &v , &n  };
    Expression *derive = a.derive("v");
    test_affichage(derive , "(1 + 0)");
    delete derive;
}

TEST( TestOperation, TestDeriveMultiplication )
{
    Variable v{ "e" };
    Nombre n{42};
    Multiplication a{  &v , &n  };
    Expression *derive = a.derive("e");
    test_affichage(derive , "((1 * 42) + (e * 0))");
    delete derive;
}

TEST( Testsimplify, TestAddition )
{
    Variable x("p");
    Nombre n(0);
    Addition a(&x, &n);
    Expression* simple = a.simplify();
 
    test_affichage(simple , "p");
    delete simple;
    
}

TEST( Testsimplify, TestMultiplication )
{
    Variable x("i");
    Nombre n(1);
    Multiplication a(&x, &n);
    Expression* simple = a.simplify();

 
    test_affichage(simple , "i");
    delete simple;
    
}

int main(int argc, char *argv[]) {
    ::testing::InitGoogleTest(&argc, argv);
    int result = RUN_ALL_TESTS();

    std::cout << "Number of instances created: " << instances_created_ << std::endl;
    std::cout << "Number of instances deleted: " << instances_destroyed_ << std::endl;
    return result;
}