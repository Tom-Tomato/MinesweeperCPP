
#include <raylib.h>
#include <iostream>
class field 
{
    private:
        int x;
        int y; 
        int mine;
        int flag;

    public:
    void placeMines();
    void neighbourMines();
    bool reveal(int x, int y);
    bool gameIsOver();
    void gameWon();
    void gameLost();
    bool inBounds(int x, int y);
};
