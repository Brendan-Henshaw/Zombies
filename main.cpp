#include <bemapiset.h>
#include <iostream>
#include <chrono>
#include <thread>
#include <cstdlib>
#include <windows.h>

#include "city.h"
#include "GameSpecs.h"

int main() {

    City city;

    std::cout << city;

    for (int i = 0; i < 10; i++) {

        HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

        COORD topLeft = { 0, 0 };

        SetConsoleCursorPosition(console, topLeft);

        city.step();

        std::cout << city;

        std::this_thread::sleep_for(std::chrono::milliseconds(300));
    }


    return 0;
}