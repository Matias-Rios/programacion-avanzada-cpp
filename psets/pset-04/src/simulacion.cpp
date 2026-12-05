#include "juego.h"
#include "Niveles.h"
#include "ColaDeComandos.h"
#include <iostream>
#include <thread>
#include <atomic>
#include <optional>
#include <string>
#include <exception>

int main(){
    try{
        Juego juego(crearNiveles());
        ColaDeComandos cola;
        std::atomic<int> enviadas(0);
        int procesadas=0;
        std::exception_ptr errorGuion;
        std::thread productor([&](){
            try{
                std::string guion="aaaa dddd r";

                for(int i=0;i<500;i++){
                    for(char tecla:guion){
                        cola.agregar(tecla);
                        enviadas++;
                    }
                }
            }
            catch(...){
                errorGuion=std::current_exception();
            }
        });
        try{
            for(int cuadro=0;cuadro<3000;cuadro++){
                std::optional<char> tecla=cola.sacar();

                while(tecla.has_value()){
                    juego.procesarComando(*tecla);
                    procesadas++;
                    tecla=cola.sacar();
                }
                juego.avanzarCuadro();
            }
        }
        catch(...){
            productor.join();
            throw;
        }
        productor.join();
        if(errorGuion){
            std::rethrow_exception(errorGuion);
        }
        std::optional<char> tecla=cola.sacar();
        while(tecla.has_value()){
            juego.procesarComando(*tecla);
            procesadas++;
            tecla=cola.sacar();
        }
        std::cout<<"Teclas enviadas: "<<enviadas.load()<<std::endl;
        std::cout<<"Teclas procesadas: "<<procesadas<<std::endl;
        std::cout<<"Partidas terminadas: "<<juego.getPartidaTerminada()<<std::endl;
        std::cout<<"Oleada actual: "<<juego.getOleadaActual()+1<<std::endl;
        if(enviadas.load()==procesadas){
            std::cout<<"Cuadra"<<std::endl;
            return 0;
        }
        else{
            std::cout<<"No cuadra"<<std::endl;
            return 1;
        }
    }
    catch(const std::exception& error){
        std::cerr<<"Error: "<<error.what()<<std::endl;
        return 1;
    }
}