#include "Feld.h"
#include "class_status.h"
#include <raylib.h>
#include <iostream>

class Game
{
    private:
    int flagCount =0;
    cBoard board;
    cStatus status;
    int openedCount = 0;
    void openAllMines();
    void flagAllMines();
    void OpenNeighbours(skoord p);

    public:
    int Width=10;
    int Height=10;
    int Mines=8;

    void newGame();
    void reveal(skoord p);
    void toogle_flag(skoord p);
    cBoard& get_Board(){ return board;}
    cStatus& get_Status(){return status;}
    int getMinesLeft(){return Mines-flagCount;}

};