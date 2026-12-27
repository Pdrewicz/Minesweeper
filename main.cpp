#include <csignal>
#include <iostream>
#include "Menu/Menu.h"
#include "Menu/MainMenu.h"


termios oldt{};


void restoreTerminal() {
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    cout << "\033[2J\033[3J\033[H" << "\033[0m" << "\033[?25h";
    rlutil::cls();
    cout << flush;
}

void handleSigint(int) {
    restoreTerminal();
    std::_Exit(0);
}

int main() {
    // Save the terminal settings and stop typed characters from being echoed.
    if (tcgetattr(STDIN_FILENO, &oldt) == 0) {
        termios raw = oldt;
        raw.c_lflag &= ~ECHO;
        tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    }

    rlutil::hidecursor();
    // Restore the terminal on exit and on Ctrl+C (SIGINT).
    std::atexit(restoreTerminal);
    std::signal(SIGINT, handleSigint);
    rlutil::cls();


    Menu mainMenu = createMainMenu(&restoreTerminal);
    mainMenu.open();

    return 0;
}
