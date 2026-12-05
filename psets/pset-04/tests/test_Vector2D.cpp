#include <gtest/gtest.h>
#include "Vector2D.h"
#include <sstream>

TEST(Vector2DTest, Suma){
    Vector2D a(2,3);
    Vector2D b(4,5);

    Vector2D resultado = a + b;

    EXPECT_EQ(resultado, Vector2D(6,8));
}

TEST(Vector2DTest, Igualdad){
    Vector2D a(2,3);
    Vector2D b(2,3);
    Vector2D c(4,5);

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a == c);
}

TEST(Vector2DTest, Salida){
    Vector2D a(2,3);

    std::ostringstream salida;
    salida << a;

    EXPECT_EQ(salida.str(), "(2,3)");
}