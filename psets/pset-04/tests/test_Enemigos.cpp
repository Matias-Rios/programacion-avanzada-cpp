#include <gtest/gtest.h>
#include "EnemigoRaso.h"
#include "EnemigoZigZag.h"
#include "Nodriza.h"

// ENEMIGO RASO

TEST(EnemigoRasoTest, Movimiento){
    EnemigoRaso enemigo(5,2);
    enemigo.mover(9,60);
    EXPECT_EQ(enemigo.getposicion(),Vector2D(5,2));
    enemigo.mover(10,60);
    EXPECT_EQ(enemigo.getposicion(),Vector2D(6,2));
}

TEST(EnemigoRasoTest, MovimientoEnBorde){
    EnemigoRaso enemigo(59,2);
    enemigo.mover(10,60);
    EXPECT_EQ(enemigo.getposicion(),Vector2D(59,3));
    enemigo.mover(20,60);
    EXPECT_EQ(enemigo.getposicion(),Vector2D(58,3));
}

TEST(EnemigoRasoTest, Disparo){
    EnemigoRaso enemigo(5,2);
    EXPECT_FALSE(enemigo.puedeDisparar(54));
    EXPECT_TRUE(enemigo.puedeDisparar(55));
    EXPECT_FALSE(enemigo.puedeDisparar(56));
    EXPECT_EQ(enemigo.getPuntos(),10);
}

// ENEMIGO ZIGZAG

TEST(EnemigoZigzagTest, Movimiento){
    EnemigoZigzag enemigo(6,0);
    enemigo.mover(4,60);
    EXPECT_EQ(enemigo.getposicion(),Vector2D(6,0));
    enemigo.mover(5,60);
    EXPECT_EQ(enemigo.getposicion(),Vector2D(7,0));
    enemigo.mover(10,60);
    EXPECT_EQ(enemigo.getposicion(),Vector2D(8,0));
    enemigo.mover(15,60);
    EXPECT_EQ(enemigo.getposicion(),Vector2D(9,0));
    enemigo.mover(20,60);
    EXPECT_EQ(enemigo.getposicion(),Vector2D(10,1));
    enemigo.mover(25,60);
    EXPECT_EQ(enemigo.getposicion(),Vector2D(9,1));
}

TEST(EnemigoZigzagTest, MovimientoEnBorde){
    EnemigoZigzag enemigo(58,2);
    enemigo.mover(5,60);
    EXPECT_EQ(enemigo.getposicion(),Vector2D(59,2));
    enemigo.mover(10,60);
    EXPECT_EQ(enemigo.getposicion(),Vector2D(59,2));
    enemigo.mover(15,60);
    EXPECT_EQ(enemigo.getposicion(),Vector2D(58,2));
    enemigo.mover(20,60);
    enemigo.mover(25,60);
    EXPECT_EQ(enemigo.getposicion(),Vector2D(56,2));
    enemigo.mover(30,60);
    EXPECT_EQ(enemigo.getposicion(),Vector2D(55,3));
}

TEST(EnemigoZigzagTest, NoDispara){
    EnemigoZigzag enemigo(5,2);
    for(int cuadro=1;cuadro<=120;cuadro++){
        EXPECT_FALSE(enemigo.puedeDisparar(cuadro));
    }
    EXPECT_EQ(enemigo.getPuntos(),20);
}

// NODRIZA

TEST(NodrizaTest, Movimiento){
    Nodriza enemigo(5,2);
    enemigo.mover(2,60);
    EXPECT_EQ(enemigo.getposicion(),Vector2D(5,2));
    enemigo.mover(3,60);
    EXPECT_EQ(enemigo.getposicion(),Vector2D(6,2));
}

TEST(NodrizaTest, MovimientoEnBorde){
    Nodriza enemigo(59,2);
    enemigo.mover(3,60);
    EXPECT_EQ(enemigo.getposicion(),Vector2D(58,2));
    enemigo.mover(6,60);
    EXPECT_EQ(enemigo.getposicion(),Vector2D(57,2));
}

TEST(NodrizaTest, Disparo){
    Nodriza enemigo(5,2);
    EXPECT_FALSE(enemigo.puedeDisparar(14));
    EXPECT_TRUE(enemigo.puedeDisparar(15));
    EXPECT_FALSE(enemigo.puedeDisparar(16));
    EXPECT_TRUE(enemigo.puedeDisparar(30));
    EXPECT_EQ(enemigo.getPuntos(),100);
}

TEST(NodrizaTest, Vidas){
    Nodriza enemigo(5,2);
    EXPECT_EQ(enemigo.getVidas(),3);
    EXPECT_TRUE(enemigo.estaViva());
    enemigo.recibirImpacto();
    EXPECT_EQ(enemigo.getVidas(),2);
    enemigo.recibirImpacto();
    EXPECT_EQ(enemigo.getVidas(),1);
    EXPECT_TRUE(enemigo.estaViva());
    enemigo.recibirImpacto();
    EXPECT_EQ(enemigo.getVidas(),0);
    EXPECT_FALSE(enemigo.estaViva());
}

TEST(NodrizaTest, CambioSimbolo){
    Nodriza enemigo(5,2);
    Grilla<char> pantalla(60,20);
    enemigo.dibujar(pantalla);
    EXPECT_EQ(pantalla.at(5,2),'N');
    enemigo.recibirImpacto();
    enemigo.dibujar(pantalla);
    EXPECT_EQ(pantalla.at(5,2),'n');
    enemigo.recibirImpacto();
    enemigo.dibujar(pantalla);
    EXPECT_EQ(pantalla.at(5,2),'n');
}