#pragma once
#include <vector>
#include <stdexcept>
#include <optional>
#include <algorithm>
class Marcador{
    private:
    int puntajeActual=0;
    std::vector<int> historial;
    public:
    int getPuntajeActual() const{
        return puntajeActual;
    }
    void sumarPuntos(int puntos){
        if(puntos<0){
            throw std::invalid_argument("Puntos negativos no validos");
        }
        puntajeActual=puntajeActual+puntos;
    }
    void guardarPartida(){
        historial.push_back(puntajeActual);
    }
    void reiniciarPuntaje(){
        puntajeActual=0;
    }
    std::optional<int> getMejorPuntaje() const{
        if(historial.empty()){
            return std::nullopt;
        }
        return *std::max_element(historial.begin(),historial.end());
    }
};