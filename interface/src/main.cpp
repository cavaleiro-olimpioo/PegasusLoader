#include <iostream>
#include <sys/ioctl.h>
#include <unistd.h>
#include "./MainPanel/MainPanel.cpp"
#include "../assets/PegasusSymbol.cpp"
#include "../assets/PegasusTitle.cpp"

#include <thread>
#include <chrono>

int main(){
    winsize w{};
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == -1){
        std::cerr << "Não foi possível ler tamanho\n";
    }



    int margin = 10;
    MainPanel::main_panel(w, margin, PegasusSymbol(), PegasusTitle());
    return 0;
}



