/*
 * Cursus CentraleSupélec - Dominante Informatique et numérique
 * 3IF1020 - Concepts des langages de programmation - TP n°3
 *
 * TestSmartExpression.cpp
 * c++ -std=c++20 -o TestSmartExpression TestSmartExpression.cpp SmartExpression.cpp -lgtest -lpthread
 */

#include <sstream>
#include <utility>

#include <gtest/gtest.h>

#include "SmartExpression.hpp"

void test_affichage(const std::shared_ptr<SmartExpression>& e, const std::string& expected) {
    std::ostringstream os;
    e->print(os);
    EXPECT_EQ(os.str(), expected);
}

TEST(TestExpression, TestNumber) {
    auto n = std::make_shared<Nombre>(333);
    test_affichage(n, "333");
}

TEST(TestExpression, TestVariable) {
    auto v = std::make_shared<Variable>("c");
    test_affichage(v, "c");
}

TEST(TestDerivation, TestDerivationNumber) {
    auto n = std::make_shared<Nombre>(32);
    auto deriv = n->derive("c");
    test_affichage(deriv, "0");
}

TEST(TestDerivation, TestDerivationVariable0) {
    auto v = std::make_shared<Variable>("l");
    auto deriv = v->derive("l");
    test_affichage(deriv, "1");
}

TEST(TestDerivation, TestDerivationVariable1) {
    auto v = std::make_shared<Variable>("x");
    auto deriv = v->derive("y");
    test_affichage(deriv, "0");
}

TEST(TestOperation, TestAddition) {
    auto v = std::make_shared<Variable>("a");
    auto n = std::make_shared<Nombre>(42);
    auto a = std::make_shared<Addition>(v, n);
    test_affichage(a, "(a + 42)");
}

TEST(TestOperation, TestDeriveAddition) {
    auto v = std::make_shared<Variable>("v");
    auto n = std::make_shared<Nombre>(42);
    auto a = std::make_shared<Addition>(v, n);
    auto derive = a->derive("v");
    test_affichage(derive, "(1 + 0)");
}

TEST(TestOperation, TestDeriveMultiplication) {
    auto v = std::make_shared<Variable>("e");
    auto n = std::make_shared<Nombre>(42);
    auto a = std::make_shared<Multiplication>(v, n);
    auto derive = a->derive("e");
    test_affichage(derive, "((1 * 42) + (e * 0))");
}

TEST(TestSimplify, TestAddition) {
    auto x = std::make_shared<Variable>("p");
    auto n = std::make_shared<Nombre>(0);
    auto a = std::make_shared<Addition>(x, n);
    auto simple = a->simplify();

    test_affichage(simple, "p");
}

TEST(TestSimplify, TestMultiplication) {
    auto x = std::make_shared<Variable>("i");
    auto n = std::make_shared<Nombre>(1);
    auto a = std::make_shared<Multiplication>(x, n);
    auto simple = a->simplify();

    test_affichage(simple, "i");
}

int main(int argc, char* argv[]) {
    ::testing::InitGoogleTest(&argc, argv);
    int result = RUN_ALL_TESTS();
    
    std::cout << "Number of instances created: " << instances_created_ << std::endl;
    std::cout << "Number of instances destroyed: " << instances_destroyed_ << std::endl;
    
    return result;
}