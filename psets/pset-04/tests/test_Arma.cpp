#include <gtest/gtest.h>
#include "Arma.h"

TEST(ArmaTest, CadenciaInicial){
    Arma arma;
    EXPECT_EQ(arma.getCadencia(),5);
}

TEST(ArmaTest, CadenciaPersonalizada){
    Arma arma(3);
    EXPECT_EQ(arma.getCadencia(),3);
}

TEST(ArmaTest, ConstructorInvalido){
    EXPECT_THROW(Arma arma(0),std::invalid_argument);
    EXPECT_THROW(Arma arma(-1),std::invalid_argument);
}

TEST(ArmaTest, CambiarCadencia){
    Arma arma;
    arma.setCadencia(3);
    EXPECT_EQ(arma.getCadencia(),3);
}

TEST(ArmaTest, CadenciaInvalida){
    Arma arma(5);
    EXPECT_THROW(arma.setCadencia(0),std::invalid_argument);
    EXPECT_EQ(arma.getCadencia(),5);
    EXPECT_THROW(arma.setCadencia(-2),std::invalid_argument);
    EXPECT_EQ(arma.getCadencia(),5);
}

TEST(ArmaTest, PrimerDisparo){
    Arma arma;
    EXPECT_TRUE(arma.puedeDisparar(0));
}

TEST(ArmaTest, FrecuenciaDisparo){
    Arma arma(5);
    arma.RegistrarDisparo(10);
    EXPECT_FALSE(arma.puedeDisparar(10));
    EXPECT_FALSE(arma.puedeDisparar(14));
    EXPECT_TRUE(arma.puedeDisparar(15));
    arma.RegistrarDisparo(15);
    EXPECT_FALSE(arma.puedeDisparar(19));
    EXPECT_TRUE(arma.puedeDisparar(20));
}

TEST(ArmaTest, DisparoRechazado){
    Arma arma(5);
    arma.RegistrarDisparo(10);
    arma.RegistrarDisparo(12);
    EXPECT_TRUE(arma.puedeDisparar(15));
}