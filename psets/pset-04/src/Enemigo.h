#pragma once
#include "Entidad.h"

class Enemigo : public Entidad{
    protected:
    int direccion=1;
    public:
    Enemigo(int x,int y,int v, char s): Entidad(x,y,v,s){
    }
    virtual void mover(int cuadro,int ancho)=0;
    virtual bool puedeDisparar(int cuadro) const=0;
    virtual int getPuntos()const=0;
};