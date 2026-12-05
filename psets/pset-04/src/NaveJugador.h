#pragma once
#include "Entidad.h"
#include "Arma.h"
class NaveJugador:public Entidad{
    private:
    Arma arma;
    public:
    NaveJugador():Entidad(30,19,3,'A'){
    }
    void mover(int direccion,int ancho){
        int SiguienteX=posicion.getPosicionX()+direccion;
        if(SiguienteX>=0 and SiguienteX<ancho){
            posicion=posicion+Vector2D(direccion,0);
        }
    }
    bool PuedeDisparar(int cuadro) const{
        return arma.puedeDisparar(cuadro);
    }
    void RegistrarDisparo(int cuadro){
        arma.RegistrarDisparo(cuadro);
    }
};