#pragma once
#include "Vector2D.h"
class Colisionable{
    public:
    virtual Vector2D getposicion() const=0;
    virtual ~Colisionable(){}
    virtual void recibirImpacto()=0;
};