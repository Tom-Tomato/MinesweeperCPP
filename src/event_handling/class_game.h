#include "../data/Feld.h"
#include "class_status.h"
#include <raylib.h>
#include <iostream>
#pragma once
class cGame
{
    private:
    int flagCount =0;  //zählt Flaggem
    cBoard board;
    cStatus status;
    int openedCount = 0; //zählt geöffnete Felder      
    void openAllMines(); //öffnet alle Minen bei Niederlage
    void flagAllMines(); //flaggt alle Minen bei Sieg
    void OpenNeighbours(skoord p); //öffnet Nachbarfelder bei null Nachbar MInen

    public:
   
    int Mines=14;  //Anzahl Minen die verteilt werden
    cGame();      //Konstuktor Spiel

    void newGame();  //erstellt ein neues leeres Spielfeld
    void reveal(skoord p);  //öffnet eine Zelle
    void toogle_flag(skoord p);  //setzt eine Flagge auf eine Zelle
    cBoard& get_Board(){ return board;} //ZUgriff auf Klasse Board
    cStatus& get_Status(){return status;} //ZUgriff auf KLasse Game State
    int getMinesLeft(){return Mines-flagCount;} //Zählt Anzahl übriger Minen
    skoord exploded; //Merkt sich Mine welche explodiert ist
    skoord getExploded() const { return exploded; }

};