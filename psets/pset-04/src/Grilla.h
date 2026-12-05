#pragma once
#include <iostream>
#include <stdexcept>
template <typename T>
class Grilla{
    private:
    int ancho;
    int alto;
    T* datos;
    public:
    Grilla(int x,int y){
        if(x<=0 or y<=0){
            throw std::invalid_argument("Medidas invalidad");
        }
        ancho=x;
        alto=y;
        datos=new T[static_cast<std::size_t>(ancho)*alto]{};  //static para evitar desbordamientos
    }
    ~Grilla(){
        delete[] datos;
    }
    T& at(int x,int y){
        if(x<0 or y<0){
            throw std::out_of_range("Posicion invalidad");
        }
        else if(x>=ancho or y>=alto){  //contamos desde 0 por eso -1
            throw std::out_of_range("Posicion invalidad");
        }
        else{
            return datos[static_cast<std::size_t>(y)*ancho+x];
        }
    }
    int getancho(){
        return ancho;
    }
    int getalto(){
        return alto;
    }
    Grilla(const Grilla& otra)=delete;
    Grilla& operator=(const Grilla& otra)=delete;  //si la otra grilla no existe
    Grilla(Grilla&& otra) noexcept{
        ancho=otra.ancho;
        alto=otra.alto;
        datos=otra.datos;
        otra.ancho=0;
        otra.alto=0;
        otra.datos=nullptr;
    }
    Grilla& operator=(Grilla&& otra) noexcept{  //si existe
        if(this!=&otra){
            delete[] datos;
            ancho=otra.ancho;
            alto=otra.alto;
            datos=otra.datos;
            otra.ancho=0;
            otra.alto=0;
            otra.datos=nullptr;
        }
        return *this;
    }
};
