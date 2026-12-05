#pragma once
#include <vector>
#include <string>
#include <stdexcept>
#include "FabricaEnemigos.h"

class Nivel{
    private:
        std::vector<std::string> filas;
    public:
    Nivel(const std::vector<std::string>& f):filas(f){
        if(filas.size()<1 or filas.size()>18){
            throw std::invalid_argument("cantidad de filas invalida");
        }
        for(std::size_t i=0; i<filas.size();i++){
            if(filas[i].size()!=60){
                throw std::invalid_argument("fila de largo distinto a 60");
            }
        }
        for(std::size_t i=0;i<filas.size();i++){
            for(std::size_t j=0;j<filas[i].size();j++){
                char c=filas[i][j];
                if(!esEnemigo(c) and c!='#' and c!=' '){
                    throw std::invalid_argument("caracter desconocido en el nivel");
                }
            }
        }
    }
    Nivel(const Nivel& otro)=delete;
    Nivel& operator=(const Nivel& otro)=delete;
    Nivel(Nivel&& otro)=default;
    Nivel& operator=(Nivel&& otro)=default;
    const std::vector<std::string>& getFilas() const{
        return filas;
    }
};