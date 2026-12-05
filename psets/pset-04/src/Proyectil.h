#pragma once
#include"Entidad.h"

class Proyectil: public Entidad{
    private:
    bool esJugador=false;
    public:
    Proyectil(int x,int y,bool jugador):Entidad(x,y,1,jugador ? '|':'!'){
        esJugador=jugador;
    }
    void mover(){
        if(esJugador){
            posicion=posicion+Vector2D(0,-1);
        }
        else{
            posicion=posicion+Vector2D(0,1);
        }
    }
    bool getEsJugador() const{
        return esJugador;
    }
};