#pragma once
#include "Nivel.h"
#include <vector>
#include <string>

inline std::vector<Nivel> crearNiveles(){
    std::vector<Nivel> niveles;
    std::vector<std::string> filas1(16,std::string(60,' '));
    for(int x=5;x<55;x+=8){
        filas1[2][x]='W';
    }
    for(int x=8;x<52;x+=12){
        filas1[15][x]='#';
        filas1[15][x+1]='#';
        filas1[15][x+2]='#';
    }
    niveles.emplace_back(filas1);
    std::vector<std::string> filas2=filas1;
    for(int x=10;x<55;x+=10){
        filas2[4][x]='M';
    }
    niveles.emplace_back(filas2);
    std::vector<std::string> filas3=filas2;
    filas3[0][15]='N';
    filas3[0][45]='N';

    filas3[6][20]='K';
    filas3[6][40]='K';
    niveles.emplace_back(filas3);
    return niveles;
}