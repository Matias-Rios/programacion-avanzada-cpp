#include <gtest/gtest.h>
#include "Grilla.h"
#include <utility>

TEST(GrillaTest, LecturaEscritura){
    Grilla<int> tabla(4,3);

    tabla.at(2,1) = 50;

    EXPECT_EQ(tabla.at(2,1), 50);
}

TEST(GrillaTest, Caracteres){
    Grilla<char> pantalla(60,20);

    pantalla.at(30,19) = 'A';

    EXPECT_EQ(pantalla.at(30,19), 'A');
}

TEST(GrillaTest, DimensionesInvalidas){
    EXPECT_THROW(Grilla<int>(-1,20), std::invalid_argument);

    EXPECT_THROW(Grilla<int>(60,0), std::invalid_argument);
}

TEST(GrillaTest,FueraDeRango){
    Grilla<int> tabla(60,20);

    EXPECT_THROW(tabla.at(-1,20),std::out_of_range);
    EXPECT_THROW(tabla.at(1,-1),std::out_of_range);
    EXPECT_THROW(tabla.at(60,4),std::out_of_range);
    EXPECT_THROW(tabla.at(1,20),std::out_of_range);
}

TEST(GrillaTest, ConstructorMovimiento){
    Grilla<int> a(4,3);
    a.at(2,1) = 50;

    Grilla<int> b = std::move(a);

    EXPECT_EQ(b.at(2,1), 50);

    // Comprobar las dimensiones de b
    EXPECT_EQ(b.getancho(),4);
    EXPECT_EQ(b.getalto(),3);
    EXPECT_EQ(a.getancho(),0);
    EXPECT_EQ(a.getalto(),0);
    // Comprobar que a queda vacia
}