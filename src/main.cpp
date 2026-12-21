#include <iostream>
#include <random>
#include <ctime>
#include <cstdlib>

 #ifdef _WIN32
 #include <windows.h>
#else
#include <unistd.h>
#endif

#include "include/func.hpp"

int main() {
    srand(time(NULL));
    generateGame();
    while(true) {
        for(int x = 0; x < width; x++) {
            for (int y = 0; y < height; y++) {
                if (game[x][y]) {
                   std::cout<<"#";
                } else {
                    std::cout<<" ";
                }
            }
            std::cout<<"\n";
        }
        my_delay();
        doStep();
        clear_console();
    }
}