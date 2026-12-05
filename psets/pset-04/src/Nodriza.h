#pragma once
#include "Enemigo.h"


class Nodriza :public Enemigo{
    public:
    Nodriza(int x,int y): Enemigo(x,y,3,'N'){
    }
    int getPuntos() const override{  //const override si la clase v. pura es const
        return 100;
    }
    bool puedeDisparar(int cuadro) const override{
        if(cuadro%15==0){
            return true;
        }
        return false;
    }
    void mover(int cuadro,int ancho) override{
        if(cuadro%3==0){
            int siguienteX=posicion.getPosicionX()+direccion;
            if(siguienteX<0 or siguienteX>=ancho){
                direccion=-direccion;
            }
            posicion=posicion+Vector2D(direccion,0);
        }
    }
    void recibirImpacto() override{
        Entidad::recibirImpacto();
        if(vidas<3){
            simbolo='n';
        }
    }
};