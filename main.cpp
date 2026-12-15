#include <iostream>
#include <chrono>
#include <thread>
#include <cstdlib>
#include <windows.h>

#include "city.h"

int main() {

    City city;

    std::cout << city;

    for (int i = 0; i < ITERATIONS; i++) {

        /* HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

        COORD topLeft = { 0, 0 };

        SetConsoleCursorPosition(console, topLeft); */

        system("cls");

        city.step();

        int humans = city.countType(HUMAN_CH);
        int zombies = city.countType(ZOMBIE_CH);

        if (humans == 0 && zombies == 0) {
            std::cout << "Extinction!\n";
            break;
        }

        std::cout << city;

        std::this_thread::sleep_for(std::chrono::milliseconds(INTERVAL));
    }


    return 0;
}