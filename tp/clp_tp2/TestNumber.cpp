/*
 * Cursus CentraleSupélec - Dominante Informatique et numérique
 * 3IF1020 - Concepts des langages de programmation - TP n°2
 *
 * TestNumber.cpp
 * c++ -std=c++20 -o TestNumber Number.cpp TestNumber.cpp -lgtest -lpthread
 */

#include <exception>
#include <sstream>
#include <string>
#include <utility>

#include <cstdlib>
#include <ctime>


#include <gtest/gtest.h>

#include "Number.hpp"

 
TEST( TestNumber, TestNumber0 )
{
    Number n{ 0 };
    std::ostringstream os;
    os << n;
    EXPECT_EQ( os.str(), "0" );
}
 
TEST( TestNumber, TestNumber12345678 )
{
    Number n{ 12345678 };
    std::ostringstream os;
    os << n;
    EXPECT_EQ( os.str(), "12345678" );
}
 
TEST( TestNumber, TestNumberBig )
{
    Number n{ 12345123451234512345UL };
    std::ostringstream os;
    os << n;
    EXPECT_EQ( os.str(), "12345123451234512345" );
}

TEST( TestNumber, TestNumberRandom )
{
    auto r{ std::rand() };
    Number n{ static_cast< unsigned long >( r )};
    std::ostringstream os;
    os << n;
    EXPECT_EQ( os.str(), std::to_string( r ));
}

TEST( TestNumber, TestNumberCopyConstructor )
{
    Number n1{ 54321 };
    Number n2{ n1 };
    std::ostringstream os;
    os << n2;
    EXPECT_EQ( os.str(), "54321");
}

TEST( TestNumber, TestNumberCopyEqual )
{
    Number n1{ 12345 };
    Number n2{ 10 };
    n2 = n1;
    std::ostringstream os;
    os << n2;
    EXPECT_EQ( os.str(), "12345");
}

TEST( TestNumber, TestNumberAdd )
{
    Number n1{ 100 };
    n1.add(10);
    std::ostringstream os;
    os << n1;
    EXPECT_EQ( os.str(), "110");
}

TEST( TestNumber, TestNumberMultiply )
{
    Number n1{ 100 };
    n1.multiply(10);
    std::ostringstream os;
    os << n1;
    EXPECT_EQ( os.str(), "1000");
}

TEST( TestNumber, TestFactorial123 )
{
    std::ostringstream os;
    os << factorial( 123 );;
    EXPECT_EQ( os.str(), "121463043670253296757662432418812958554542170884833823153289181618292"
                         "358923621676688311569606126402021707358352212940477825910915704116514"
                         "72186029519906261646730733907419814952960000000000000000000000000000" );
}

TEST( TestNumber, TestLecture )
{
    Number n1{ "100" };
    std::ostringstream os;
    os << n1;
    EXPECT_EQ( os.str(), "100");
}

TEST( TestNumber, TestOperateurIn )
{
    std::string nombre = "2148950428723410808374420839428342845423847234782";
    Number n1{ 333 };
    std::istringstream is{ nombre };
    std::ostringstream os;
    is >> n1;
    os << n1;
    EXPECT_EQ(os.str(), nombre);
}

TEST( TestNumber, TestAvance ){
    // Test de l'opérateur +=
    Number n1{ 333 };
    n1 += 100;
    std::ostringstream os;
    os << n1;
    EXPECT_EQ(os.str(), "433");

    // Test de l'opérateur *=
    Number n2{ 50 };
    n2 *= 4;
    std::ostringstream os2;
    os2 << n2;
    EXPECT_EQ(os2.str(), "200");

    // Test de l'opérateur +
    Number n3 = n1 + 567;
    std::ostringstream os3;
    os3 << n3;
    EXPECT_EQ(os3.str(), "1000");

    // Test de l'opérateur *
    Number n4 = n3 * 2;
    std::ostringstream os4;
    os4 << n4;
    EXPECT_EQ(os4.str(), "2000");

    // Test de l'affectation par déplacement
    Number n5 = std::move(n4);
    std::ostringstream os5;
    os5 << n5;
    EXPECT_EQ(os5.str(), "2000");

    // Vérification que n4 a été vidé après le déplacement
    std::ostringstream os6;
    os6 << n4;
    EXPECT_EQ(os6.str(), "");
}

int main( int argc, char * argv[] )
{
    std::srand( std::time( nullptr ));
    ::testing::InitGoogleTest( &argc, argv );
    return RUN_ALL_TESTS();
}
