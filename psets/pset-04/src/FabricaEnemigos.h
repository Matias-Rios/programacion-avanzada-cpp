#pragma once
#include "Enemigo.h"
#include "EnemigoRaso.h"
#include "EnemigoZigZag.h"
#include "Nodriza.h"
#include "kamikaze.h"
#include <memory>
#include <stdexcept>
#include <string>
inline std::unique_ptr<Enemigo> crearEnemigo(char c,int x,int y){
    if(c=='W'){
        return std::make_unique<EnemigoRaso>(x,y);
    }
    else if(c=='M'){
        return std::make_unique<EnemigoZigzag>(x,y);
    }
    else if(c=='N'){
        return std::make_unique<Nodriza>(x,y);
    }
    else if(c=='K'){
        return std::make_unique<Kamikaze>(x,y);
    }
    throw std::invalid_argument("Enemigo desconocido");
}
inline std::string simbolosEnemigos(){
    return "WMNK";
}
inline bool esEnemigo(char c){
    return simbolosEnemigos().find(c)!=std::string::npos;
}