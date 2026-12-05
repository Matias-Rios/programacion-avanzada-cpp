#pragma once
#include "NaveJugador.h"
#include "Proyectil.h"
#include "Enemigo.h"
#include "FabricaEnemigos.h"
#include "Nivel.h"
#include "Marcador.h"
#include "Grilla.h"
#include <vector>
#include <memory>
#include <map>
#include <algorithm>
#include <utility>
#include <stdexcept>
#include <optional>
#include <string>

class Juego{
    private:
    int const ancho=60;
    int const alto=20;
    int cuadro=0;
    int oleadaActual=0;
    bool partidaTerminada=false;
    bool victoria=false;
    NaveJugador nave;
    Marcador marcador;
    std::vector<std::unique_ptr<Enemigo>> enemigos;
    std::vector<std::unique_ptr<Proyectil>> proyectiles;
    std::vector<Nivel> niveles;
    Grilla<char> pantalla;
    Grilla<int> bunkeres;
    public:
    Juego(std::vector<Nivel> n):niveles(std::move(n)),pantalla(ancho,alto),bunkeres(ancho,alto){ 
        if(niveles.size()<3){
            throw std::invalid_argument("Niveles insuficientes");
        }
        validarOleadas();
        cargarOleada();
    }
    void procesarComando(char tecla){
        auto it=comandos.find(tecla);
        if(it==comandos.end()){
            return;
        }
        switch(it->second){
        case Comando::Izquierda:
        if(!partidaTerminada){
            nave.mover(-1,ancho);
        }
            break;
        case Comando::Derecha:
        if(!partidaTerminada){
            nave.mover(1,ancho);
        }
            break;
        case Comando::Salir:
            salir=true;
            break;
        case Comando::Disparar:
         if(!partidaTerminada){
            dispararJugador();
         }
            break;
        case Comando::Reiniciar:
        if(partidaTerminada){
            reiniciarPartida();
        }
            break;
        }
    }
    void avanzarCuadro(){
        if(partidaTerminada or salir){
            return;
        }
        cuadro++;
        moverProyectiles();
        moverEnemigos();
        dispararEnemigos();
        colisionesFueraPantalla();
        colisionesBunkeres();
        colisionesEntidades();
        colisionesEnemigos();
        eliminarDestruidos();
        comprobarEstado();
    }
    void dibujar(){
        limpiarPantallaJuego();
        dibujarBunkeres();
        dibujarEntidades();
    }
        int getAncho() const{
        return ancho;
    }
    int getAlto() const{
        return alto;
    }
    int getCuadro() const{
        return cuadro;
    }
    int getOleadaActual() const{
        return oleadaActual;
    }
    bool getPartidaTerminada() const{
        return partidaTerminada;
    }
    bool getVictoria() const{
        return victoria;
    }
    bool getSalir() const{
        return salir;
    }
    int getVidas() const{
        return nave.getVidas();
    }
    int getPuntaje() const{
        return marcador.getPuntajeActual();
    }
    char getCelda(int x,int y){
        return pantalla.at(x,y);
    }

    Vector2D getPosicionNave() const{
        return nave.getposicion();
    }

    std::size_t getCantidadEnemigos() const{
        return enemigos.size();
    }

    std::size_t getCantidadProyectiles() const{
        return proyectiles.size();
    }

    std::optional<int> getMejorPuntaje() const{
        return marcador.getMejorPuntaje();
    }
    private:
    void cargarOleada(){
        enemigos.clear();
        proyectiles.clear();
        for(int i=0;i<ancho;i++){
            for(int j=0;i<alto;i++){
                bunkeres.at(i,j)=0;
            }
        }
        const std::vector<std::string>& filas=
        niveles[oleadaActual].getFilas();
        for(std::size_t y=0;y<filas.size();y++){
            for(std::size_t x=0;x<filas[y].size();x++){
                char c=filas[y][x];
                if(c=='#'){
                    bunkeres.at(x,y)=3;
                }
                else if(c=='W'){
                    enemigos.push_back(std::make_unique<EnemigoRaso>(x,y));
                }
                else if(c=='M'){
                    enemigos.push_back(std::make_unique<EnemigoZigzag>(x,y));
                }
                else if(c=='N'){
                    enemigos.push_back(std::make_unique<Nodriza>(x,y));
                }
            }
        }
    }
    void validarOleadas(){
        std::string encontrados;
        for(const Nivel& nivel:niveles){
            for(const std::string& fila : nivel.getFilas()){
                encontrados+=fila;
            }
        }
        for(char c:simbolosEnemigos()){
            if(encontrados.find(c)==std::string::npos){
                throw std::invalid_argument("Oleadas incompletas");
            }
        }
        if(encontrados.find('#')==std::string::npos){
            throw std::invalid_argument("Faltan bunkeres");
        }
    }
    void dispararJugador(){
        if(nave.PuedeDisparar(cuadro)){
            Vector2D posicion=nave.getposicion();
            int x=posicion.getPosicionX();
            int y=posicion.getPosicionY()-1;
            proyectiles.push_back(std::make_unique<Proyectil>(x,y,true));
            nave.RegistrarDisparo(cuadro);
        }
    }
    void moverProyectiles(){
        for(const auto& proyectil: proyectiles){
            proyectil->mover();
        }
    }
    void moverEnemigos(){
    for(const auto& enemigo : enemigos){
        enemigo->mover(cuadro,ancho);
    }
    }
    void dispararEnemigos(){
        for(const auto& enemigo:enemigos){
            if(enemigo->puedeDisparar(cuadro)){
                Vector2D posicion=enemigo->getposicion();
                int x=posicion.getPosicionX();
                int y=posicion.getPosicionY()+1;
                proyectiles.push_back(std::make_unique<Proyectil>(x,y,false));
            }
        }
    }
    void reiniciarPartida(){
        cuadro=0;
        oleadaActual=0;
        partidaTerminada=false;
        victoria=false;
        nave=NaveJugador();
        marcador.reiniciarPuntaje();
        cargarOleada();
    }
    void colisionesFueraPantalla(){
        for(const auto& proyectil: proyectiles){
            Vector2D posicion=proyectil->getposicion();
            int x=posicion.getPosicionX();
            int y=posicion.getPosicionY();
            if(x<0 or x>=ancho or y<0 or y>=alto){
                proyectil->recibirImpacto();
            }
        }
    }
    void colisionesBunkeres(){
        for(const auto& proyectil:proyectiles){
            if(!proyectil->estaViva()){
                continue;
            }
            Vector2D posicion=proyectil->getposicion();
            int x=posicion.getPosicionX();
            int y=posicion.getPosicionY();
            if(bunkeres.at(x,y)>0){
                bunkeres.at(x,y)=bunkeres.at(x,y)-1;
                proyectil->recibirImpacto();
            }
        }
    }
    void colisionesEnemigos(){
        for(const auto& enemigo : enemigos){
            if(!enemigo->estaViva()){
                continue;
            }
            Vector2D posicion=enemigo->getposicion();
            int x=posicion.getPosicionX();
            int y=posicion.getPosicionY();

            if(y>=alto-1){
                while(nave.estaViva()){
                    nave.recibirImpacto();
                }
            }
            else if(bunkeres.at(x,y)>0){
                bunkeres.at(x,y)=0;
            }
        }   
    }
    void colisionesEntidades(){
        for(const auto& proyectil:proyectiles){
            if(!proyectil->estaViva()){
                continue;
            }
            if(!proyectil->getEsJugador()){
                if(proyectil->getposicion()==nave.getposicion()){
                    nave.recibirImpacto();
                    proyectil->recibirImpacto();
                }
            }
            else{
                auto it=std::find_if(
                    enemigos.begin(),
                    enemigos.end(),
                    [&](const auto& enemigo){
                        return enemigo->estaViva() and
                        enemigo->getposicion()==proyectil->getposicion();
                    }
                );
                    if(it!=enemigos.end()){
                        (*it)->recibirImpacto();
                        proyectil->recibirImpacto();
                        if(!(*it)->estaViva()){
                        marcador.sumarPuntos((*it)->getPuntos());
                    }
                }
            }
        }
    }
    void eliminarDestruidos(){
        enemigos.erase(
            std::remove_if(
                enemigos.begin(),
                enemigos.end(),
                [](const auto& enemigo){
                    return !enemigo->estaViva();
                }
            ),
            enemigos.end()
        );
        proyectiles.erase(
            std::remove_if(
                proyectiles.begin(),
                proyectiles.end(),
                [](const auto& proyectil){
                    return !proyectil->estaViva();
                }
            ),
            proyectiles.end()
        );
    }
    void comprobarEstado(){
        if(!nave.estaViva()){
            partidaTerminada=true;
            victoria=false;
            marcador.guardarPartida();
            return;
        }
        if(enemigos.empty()){
            if(static_cast<std::size_t>(oleadaActual+1)<niveles.size()){
                oleadaActual++;
                cargarOleada();
            }
            else{
                partidaTerminada=true;
                victoria=true;
                marcador.guardarPartida();
            }
        }
    }
    void limpiarPantallaJuego(){
        for(int y=0;y<alto;y++){
            for(int x=0;x<ancho;x++){
                pantalla.at(x,y)=' ';
            }
        }
    }
    void dibujarBunkeres(){
        for(int y=0;y<alto;y++){
            for(int x=0;x<ancho;x++){
                int resistencia=bunkeres.at(x,y);

                if(resistencia==3){
                    pantalla.at(x,y)='#';
                }
                else if(resistencia==2){
                    pantalla.at(x,y)='+';
                }
                else if(resistencia==1){
                    pantalla.at(x,y)='.';
                }
                else{
                    pantalla.at(x,y)=' ';
                }
            }
        }
    }
    void dibujarEntidades(){
        for(const auto& enemigo : enemigos){
            enemigo->dibujar(pantalla);
        }
        for(const auto& proyectil: proyectiles){
            proyectil->dibujar(pantalla);
        }

        if(nave.estaViva()){
            nave.dibujar(pantalla);
            }
    }
    enum class Comando{
        Izquierda,
        Derecha,
        Disparar,
        Reiniciar,
        Salir
    };
    std::map<char, Comando> comandos={{'a', Comando::Izquierda},{'A', Comando::Izquierda},{'d', Comando::Derecha},{'D', Comando::Derecha},
    {' ', Comando::Disparar},{'r', Comando::Reiniciar},{'R', Comando::Reiniciar},{'q', Comando::Salir},{'Q', Comando::Salir}};
    bool salir=false;
};
