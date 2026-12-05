#pragma once
#include <stdexcept>
class Arma{
    private:
    int cadencia;
    bool YaDisparo=false;
    int UltimoDisparo=0;
    public:
    Arma(int c=5){
        setCadencia(c);
    }
    int getCadencia() const{
        return cadencia;
    }
    void setCadencia(int c){
        if(c<1){
            throw std::invalid_argument("Cadencia invalida");
        }
        cadencia=c;
    }
    bool puedeDisparar(int cuadro) const{
        if(!YaDisparo){
            return true;
        }
        return cuadro-UltimoDisparo>=cadencia;
    }
    void RegistrarDisparo(int cuadro){
        if(puedeDisparar(cuadro)){
            UltimoDisparo=cuadro;
            YaDisparo=true;
        }
    }
};