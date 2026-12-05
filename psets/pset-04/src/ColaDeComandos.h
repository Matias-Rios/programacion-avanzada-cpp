#pragma once
#include <queue>
#include <mutex>
#include <optional>

class ColaDeComandos{
    private:
    std::queue<char> cola;
    std::mutex candado;
    public:
    void agregar(char tecla){
        std::lock_guard<std::mutex> guardia(candado);
        cola.push(tecla);
    }
    std::optional<char> sacar(){
        std::lock_guard<std::mutex>guardia(candado);
        if(cola.empty()){
            return std::nullopt;
        }
        char tecla=cola.front();
        cola.pop();
        return tecla;
    }
};