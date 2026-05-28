#include "../lib_interface/interfase.h"
#include <clocale>
#include <windows.h>

int main() {
    SetConsoleOutputCP(65001);
    setlocale(LC_ALL, ".UTF8");

    Application app;
    app.run();

    return 0;
}