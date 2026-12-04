#include <iostream>
#include <termios.h>
#include <unistd.h>
#include <sys/select.h>


bool keyPressed() {
    termios oldt, newt;

    // Salva as configurações atuais do terminal
    tcgetattr(STDIN_FILENO, &oldt);

    newt = oldt;

    // Desativa o modo de entrada por linha e o eco
    newt.c_lflag &= ~(ICANON | ECHO);

    // Aplica as novas configurações
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    // Verifica se existe uma tecla disponível
    fd_set set;
    FD_ZERO(&set);
    FD_SET(STDIN_FILENO, &set);

    timeval timeout = {0, 0};

    int result = select(
        STDIN_FILENO + 1,
        &set,
        nullptr,
        nullptr,
        &timeout
    );

    bool pressed = false;

    if (result > 0 && FD_ISSET(STDIN_FILENO, &set)) {
        char key;
        read(STDIN_FILENO, &key, 1);

        pressed = (key == 'q' || key == 'Q');
    }

    // Restaura as configurações originais
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

    return pressed;
}