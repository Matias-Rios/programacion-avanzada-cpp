#include "terminal.h"
#include "ModoTerminal.h"
#include "juego.h"
#include "ColaDeComandos.h"
#include "Niveles.h"
#include <iostream>
#include <thread>
#include <atomic>
#include <vector>
#include <numeric>
#include <algorithm>
#include <optional>
#include <string>
#include <exception>

void mostrarJuego(Juego& juego){
    juego.dibujar();
    irAlInicio();
    std::cout<<"Puntos: "<<juego.getPuntaje();
    std::cout<<" | Vidas: "<<juego.getVidas();
    std::cout<<" | Oleada: "<<juego.getOleadaActual()+1;
    std::cout<<"                    "<<std::endl;
    for(int y=0;y<juego.getAlto();y++){
        std::cout<<"|";
        for(int x=0;x<juego.getAncho();x++){
            std::cout<<juego.getCelda(x,y);
        }
        std::cout<<"|"<<std::endl;
    }
    std::string mensaje;
    if(juego.getPartidaTerminada()){
        if(juego.getVictoria()){
            mensaje="Ganaste! R: Reiniciar | Q: Salir";
        }
        else{
            mensaje="Perdiste! R: Reiniciar | Q: Salir";
        }
    }
    else{
        mensaje="A: Izquierda | D: Derecha | Espacio: Disparar | Q: Salir";
    }
    mensaje.resize(62,' ');
    std::cout<<mensaje<<std::endl;
}

void mostrarEstadisticas(const std::vector<long long>& tiempos,const Juego& juego){
    double promedio=0;
    long long peor=0;
    if(!tiempos.empty()){
        promedio=std::accumulate(tiempos.begin(),tiempos.end(),0.0)/tiempos.size();
        peor=*std::max_element(tiempos.begin(),tiempos.end());
    }
    auto cuadrosLentos=std::count_if(
        tiempos.begin(),
        tiempos.end(),
        [](long long tiempo){
            return tiempo>16700;
        }
    );
    std::cout<<std::endl;
    std::cout<<"Cuadros: "<<tiempos.size()<<std::endl;
    std::cout<<"Promedio por cuadro: "<<promedio<<" us"<<std::endl;
    std::cout<<"Peor cuadro: "<<peor<<" us"<<std::endl;
    std::cout<<"Cuadros sobre 16,7 ms: "<<cuadrosLentos<<std::endl;
    std::optional<int> mejor=juego.getMejorPuntaje();
    if(mejor.has_value()){
        std::cout<<"Mejor puntaje: "<<*mejor<<std::endl;
    }
    else{
        std::cout<<"Mejor puntaje: ninguna partida terminada"<<std::endl;
    }
}

int main(){
    try{
        Juego juego(crearNiveles());
        ColaDeComandos cola;
        std::atomic<bool> terminar(false);
        std::vector<long long> tiempos;
        std::exception_ptr errorTeclado;

        {
            ModoTerminal modo;
            limpiarPantalla();
            std::thread teclado([&](){
                try{
                    while(!terminar.load()){
                        std::optional<char> tecla=leerTecla(20);
                        if(tecla.has_value()){
                            cola.agregar(*tecla);
                        }
                    }
                }
                catch(...){
                    errorTeclado=std::current_exception();
                    terminar.store(true);
                }
            });
            try{
                while(!juego.getSalir() and !terminar.load()){
                    auto inicio=microsegundos();
                    std::optional<char> tecla=cola.sacar();
                    while(tecla.has_value()){
                        juego.procesarComando(*tecla);

                        if(juego.getSalir()){
                            break;
                        }
                        tecla=cola.sacar();
                    }
                    if(juego.getSalir()){
                        break;
                    }
                    juego.avanzarCuadro();
                    mostrarJuego(juego);
                    auto fin=microsegundos();
                    tiempos.push_back(fin-inicio);
                    esperarMilisegundos(50);
                }
            }
            catch(...){
                terminar.store(true);
                teclado.join();
                throw;
            }
            terminar.store(true);
            teclado.join();

            if(errorTeclado){
                std::rethrow_exception(errorTeclado);
            }
        }
        mostrarEstadisticas(tiempos,juego);
    }
    catch(const std::exception& error){
        std::cerr<<"Error: "<<error.what()<<std::endl;
        return 1;
    }
    return 0;
}