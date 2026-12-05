#pragma once
#include "Dibujable.h"
#include "Colisionable.h"
#include "Grilla.h"
class Entidad : public Dibujable, public Colisionable{
    protected:
        Vector2D posicion;
        int vidas;
        char simbolo;
    public:
    Entidad(int x,int y,int v,char s):posicion(x,y){
        vidas=v;
        simbolo=s;
    }
    virtual ~Entidad()=0;
    Vector2D getposicion() const override{
        return posicion;
    }
    void recibirImpacto() override{
        if(vidas>0){
            vidas=vidas-1;
        }
    }
    int getVidas() const{
        return vidas;
    }
    bool estaViva() const{
        if(vidas<=0){
            return false;
        }
        return true;
    }
    void dibujar(Grilla<char>& pantalla) const override{
        int x=posicion.getPosicionX();
        int y=posicion.getPosicionY();
        if(x>=0 and y>=0 and x<pantalla.getancho() and y<pantalla.getalto()){
            pantalla.at(x,y) = simbolo;
        }
    }
};
inline Entidad::~Entidad(){}