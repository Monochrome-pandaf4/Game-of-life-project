#include <iostream>
#include <random>
#include <ctime>
#include <cstdlib>

 #ifdef _WIN32
 #include <windows.h>
#else
#include <unistd.h>
#endif


const int width = 32;
const int height = 64;
bool game[width][height] = {false};
bool backgame[width][height] = {false};

bool random_bool() {
    return rand() % 2;
}

void generateGame() {
    for(int x = 0; x<width; x++)
        for(int y = 0; y<height; y++) {
            game[x][y] = random_bool();
        }
}

int countNeighbours(int c, int u) {
    int count = 0;
    for (int x = c - 1; x <= c + 1; x++) {
        for (int y = u - 1; y <= u + 1; y++) {
            if (x == c && y == u) 
                continue;
            int _x = x;
            int _y = y;

            if (_x == -1) {
                _x = width - 1;
            }
            if (_x == width) {
                _x = 0;
            }
            if (_y == -1) {
                _y = height - 1;
            }
            if (_y == height) {
                _y = 0;
            }
            if (game[_x][_y] == true) {
                count++;
            }
        }
    }
    return count;
}

void doStep() {
    for(int x = 0; x<width; x++)
        for(int y = 0; y<height; y++) {
            int count = countNeighbours(x, y);
            if (game[x][y] == true) {
                if(count >=2 && count <=3) {
                    backgame[x][y] = true;
                } else {
                    backgame[x][y] = false;
                }
            } else {
                 if (count == 3) {
                    backgame[x][y] = true;
                 } else {
                    backgame[x][y] = false;
                 }
            }
        }
    for (int x = 0; x < width; x++)
        for (int y = 0; y < height; y++)
        {
            game[x][y] = backgame[x][y];
            backgame[x][y] = false;
        }
}

void clear_console() {
    #ifdef _WIN32
    system("cls");
    #else
    std::system("clear");
    #endif
}

void my_delay() {
 #ifdef _WIN32
    Sleep(100);
    #else
    usleep(100000);
    #endif
}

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