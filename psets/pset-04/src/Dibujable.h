#pragma once
#include <iostream>
#include "Grilla.h"
class Dibujable{
    public:
    virtual void dibujar(Grilla<char>& pantalla) const =0 ;
    virtual ~Dibujable(){}

};