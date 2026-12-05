#pragma once
#include "Enemigo.h"

class EnemigoRaso: public Enemigo{
    private:
    int columnaInicial;
    public:
    EnemigoRaso(int x,int y):Enemigo(x,y,1,'W'){
        columnaInicial=x;
    }
    int getPuntos() const override{  //const override si la clase v. pura es const
        return 10;
    }
    bool puedeDisparar(int cuadro) const override{
        if((cuadro+columnaInicial)%60==0){
            return true;
        }
        return false;
    }
    void mover(int cuadro,int ancho) override{
        if(cuadro%10==0){
            int siguienteX=posicion.getPosicionX()+direccion;
            if(siguienteX<0 or siguienteX>=ancho){
                posicion=posicion+Vector2D(0,1);
                direccion=-direccion;
            }
            else{
                posicion=posicion+Vector2D(direccion,0);
            }
        }
    }
};
