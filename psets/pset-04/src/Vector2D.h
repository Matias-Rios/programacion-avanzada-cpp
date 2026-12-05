#pragma once
#include <iostream>

class Vector2D{
    private:
    int posicionX=0;
    int posicionY=0;
    public:
    Vector2D(int x,int y){
        posicionX=x;
        posicionY=y;
    }
    int getPosicionX() const{
        return posicionX;
    }
    int getPosicionY() const{
        return posicionY;
    }
    Vector2D operator+(const Vector2D& otro) const{
        return Vector2D(posicionX+otro.posicionX,posicionY+otro.posicionY);
    }
    bool operator==(const Vector2D& otro) const {
        return posicionX==otro.posicionX and posicionY == otro.posicionY;
    }
    friend std::ostream& operator<<(std::ostream& os, const Vector2D& otro){ // permite usar atributos privados el friend
        os<<"("<<otro.posicionX<<","<<otro.posicionY<<")";
        return os;
    }
};
