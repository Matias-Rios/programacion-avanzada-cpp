#include <gtest/gtest.h>
#include "Nivel.h"

TEST(NivelTest, NivelValido){
    std::string filas(60,' ');
    filas[5]='W';
    std::vector<std::string> descripcion={filas};
    Nivel nivel(descripcion);
    EXPECT_EQ(nivel.getFilas().size(),1);
    EXPECT_EQ(nivel.getFilas()[0].size(),filas.size());
    EXPECT_EQ(nivel.getFilas()[0][5],'W');
}

TEST(NivelTest, LongitudFilaInvalida){
    std::vector<std::string> descripcion;
    EXPECT_THROW(Nivel nivel(descripcion),std::invalid_argument);
}
TEST(NivelTest, CantidadFilasInvalida){
    std::string filas(59,' ');
    std::vector<std::string> descripcion={filas};
    EXPECT_THROW(Nivel nivel(descripcion),std::invalid_argument);
}
TEST(NivelTest, CaracterDesconocido){
    std::string filas(60,' ');
    filas[5]='X';
    std::vector<std::string> descripcion={filas};
    EXPECT_THROW(Nivel nivel(descripcion),std::invalid_argument);
}
