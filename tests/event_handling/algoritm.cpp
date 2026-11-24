#include <raylib.h>
#include <iostream>
#include <chrono>
#include <algorithm>
#include <queue>
#include <cstdlib>
#include <random>
#include "values.h"
#include "class_field.h"
using namespace std;



//liefert bei jedem aufruf einen anderen startwert für den ZUfallsgenerator
static unsigned int randomSeed() {
    std::random_device rd;
    const auto now = std::chrono::high_resolution_clock::now().time_since_epoch().count();
    return rd() ^ static_cast<unsigned int>(now);
}

//inBounds prüft ob (x,y) im Spielfeld
bool field::inBounds(int x, int y)
{
   return x>=0 && x<fieldsx && y>=0 && y<fieldsy;
}

//Minenverteilung
void field::placeMines()
{
    const int total=fieldsx*fieldsy;
    
}




//Flaggenverteilung






//Nachbar Minen ausrechnen
void field::neighbourMines()
{
    for (int y = 0; y < fieldsy; ++y) {
        for (int x = 0; x < fieldsx; ++x) {
            int count = 0;
            for (int dy = -1; dy <= 1; ++dy) {
                for (int dx = -1; dx <= 1; ++dx) {
                    if (dx == 0 && dy == 0) continue;  // das Feld selbst auslassen
                    const int nx = x + dx;
                    const int ny = y + dy;
                    if (inBounds(nx, ny) && field(nx, ny).isMine()) ++count;
                }
            }
            at(x, y).setCount(count);
        }
    }
}
}


//Alle Fleder aufdecken wenn diese leer sind


//Aufdecken
bool field::reveal(int x, int y){
 if (gameIsOver()) return false;

}


//Spiel gewonnen
void field::gameWon()
{
    
}



//Spiel verloren
void field::gameLost()
{
     
}






