#pragma once
#include "Enemigo.h"

class EnemigoZigzag :public Enemigo{
    private:
    int avance=0;
    public:
    EnemigoZigzag(int x,int y): Enemigo(x,y,1,'M'){
    }
    int getPuntos() const override{  //const override si la clase v. pura es const
        return 20;
    }
    bool puedeDisparar(int) const override{
        return false;
    }
    void mover(int cuadro,int ancho) override{
        if(cuadro%5==0){
            int siguienteX=posicion.getPosicionX()+direccion;
            if(siguienteX<0 or siguienteX>=ancho){
                direccion=-direccion;
                avance=0;
            }
            else{
                posicion=posicion+Vector2D(direccion,0);
                avance=avance+1;
                if(avance==4){
                    posicion=posicion+Vector2D(0,1);
                    direccion=-direccion;
                    avance=0; 
                }
            }
        }
    }
};