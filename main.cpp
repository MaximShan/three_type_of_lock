#include "data.h"
#include <iostream>
#include "Windows.h"

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    std::cout << "Демонстрация работы с потоками: " << std::endl;
    demonstrateSwap();

    std::cout << "\nМногопоточное использование: " << std::endl;
    threadExample();

    return 0;
}