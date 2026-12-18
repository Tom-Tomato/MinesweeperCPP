#include <raylib.h>
#include <iostream>
#include <chrono>
#include <random>
#include "class_game.h" 
using namespace std;


cGame::cGame()
{
    std::random_device rd;                                //Zufallsfunktion aus KI
    unsigned int seed = rd() ^ static_cast<unsigned int>(
        std::chrono::high_resolution_clock::now().time_since_epoch().count());
    board.setSeed(static_cast<int>(seed));

    newGame();
}
void cGame::newGame()                   //neues Spiel Feld wird geleert und alle Variablen initialisiert
{
   board.newGame(10, 10, Mines);           //Spielfeld mit 10 Höhe und 10 Breite zudem werden 14 Minen verteilt
   status.setReady();
   openedCount=0;
   flagCount=0;
   exploded.x = -1;
   exploded.y = -1;
}

void cGame::OpenNeighbours(skoord p)        //Wenn keine anliegenden Minen breite sich aufgedeckter Bereich auf nachbarn aus
{
     
    if (board.getCell(p).getState() != 0) {return;} 

    board.setOpenCell(p);
    openedCount++;
    if (board.getCell(p).getNumNeighbours() > 0) {return;}   //aufdecken wird bei Zahl >0 beendet
    for (skoord q : board.getNeighboursPos(p)) 
    {
        OpenNeighbours(q);
    }
}

void cGame::openAllMines()                                 //Öffnet bei Niederlage alle übrigen Minen
{
    skoord p;
    for (p.y = 0; p.y < board.getYsize(); p.y++)           
    {
        for (p.x = 0; p.x < board.getXsize(); p.x++)
        {
            if (board.getCell(p).getIsMine() && board.getCell(p).getState() == 0)
            {
                board.setOpenCell(p);
            }
}
}
}

void cGame::flagAllMines()                             // Alle übrigen Minen werden bei Sieg geflaggt
{
    skoord p;
     for (p.y = 0; p.y < board.getYsize(); p.y++)
     {
        for (p.x = 0; p.x < board.getXsize(); p.x++)
        {
            if (board.getCell(p).getIsMine() && board.getCell(p).getState() == 0) 
            {
                board.toggleFlagCell(p);
                flagCount++;
            }
}
}
}

void cGame::toogle_flag(skoord p)                      //Flagge setzen
{
    if(status.isOver())
    {
        return;
    }
    if(board.toggleFlagCell(p)==0)
    {
        if(board.getCell(p).getState()==2)           //Wenn Feld ist nicht aufgedeckt
        {
            flagCount++;                             //Flaggenzähler raufzählen
        }
        else flagCount--;                            //Wenn schon offen dann wird Flagge entfernt also Flaggenzähler wieder runter
    }
}

void cGame::reveal(skoord p)                        //Feld aufdecken
{
    if (status.isOver() || !board.inBounds(p)){return;}     //außerhalb oder Spiel vorbei
    if (board.getCell(p).getState() != 0) {return;}         //ist bereits offen oder eine Flagge ist drauf
    if(status.ready)                                        //Minen werden beim ersten Klick verteilt
    {
        board.placeMineRnd(p);
        status.setPlaying();
    }
    if(board.getCell(p).getIsMine())                     //Mine wird aufgedeckt Spiel ist verloren
    {
        board.setOpenCell(p);
        exploded = p;
        status.setLost();
        openAllMines();
        return;
    }
    OpenNeighbours(p);                                   //alle Felder mit Minen aufgedeckt Spiel ist gewonnen
    if(openedCount == board.getXsize()*board.getYsize()-board.getNumMines())
    {
        status.setWon();
        flagAllMines();

    }


}
