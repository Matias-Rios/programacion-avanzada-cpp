#pragma once

class ModoTerminal{
    public:
    ModoTerminal(){
        activarModoCrudo();
    }
    ~ModoTerminal(){
        restaurarTerminal();
    }
    ModoTerminal(const ModoTerminal& otro)=delete;
    ModoTerminal& operator=(const ModoTerminal& otro)=delete;
};