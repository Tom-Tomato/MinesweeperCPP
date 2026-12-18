#pragma once
#include "../data/Feld.h"
#include "class_status.h"
#include <raylib.h>
#include <iostream>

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
    skoord exploded; //Merkt sich Mine welche explodiert ist
    public:
   
    int Mines=14;  //Anzahl Minen die verteilt werden
    cGame();      //Konstuktor Spiel

    void newGame();  //erstellt ein neues leeres Spielfeld
    void reveal(skoord p);  //öffnet eine Zelle
    void toogle_flag(skoord p);  //setzt eine Flagge auf eine Zelle
   const cBoard& get_Board() const { return board;} //ZUgriff auf Klasse Board
    const cStatus& get_Status() const {return status;} //ZUgriff auf KLasse Game State
    int getMinesLeft() const {return Mines-flagCount;} //Zählt Anzahl übriger Minen
    skoord getExploded() const {return exploded; }

};