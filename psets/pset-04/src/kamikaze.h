#pragma once
#include "Enemigo.h"

class Kamikaze: public Enemigo{
    public:
    Kamikaze(int x,int y):Enemigo(x,y,1,'K'){
    }
    int getPuntos() const override{  //const override si la clase v. pura es const
        return 40;
    }
    bool puedeDisparar(int) const override{
        return false;
    }
    void mover(int cuadro,int) override{
        if(cuadro%8==0){
            posicion=posicion+Vector2D(0,1);
        }
    }
};
