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
    Variable v{ "x" };
    test_affichage(&v, "x");
}

int main( int argc, char * argv[] )
{
    ::testing::InitGoogleTest( &argc, argv );
    return RUN_ALL_TESTS();
}
