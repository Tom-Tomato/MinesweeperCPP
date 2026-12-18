#pragma once
#include <vector>
#include <random>

class cCell{
    private:
    bool mine = false; //Mine ja/nein
    int numNeighbours = 0; //anzahl der Nachbarmienen
    int state = 0; //0 = closed, 1 = open, 2 = flag


    bool toggleFlag(); //schaltet Flagge um, gibt TRUE zurück wenn sich etwas geändert hat 
    bool setOpen(); //öffnet Zelle, gibt TRUE zurück wenn sich etwas geändert hat 
    void setMine(); //setzt Mine auf die Zelle
    void setNumNeighbours(int n); //setzt numNeighbours auf die Anzahl der Minen in den unmittelbar anliegenden Zellen

    friend class cBoard; //friend zugriff auf Zelle

    public:
    bool getIsMine() const; //gibt TRUE zurück, falls sich eine Mine auf der Zelle befindet
    int getNumNeighbours() const; //gibt die Zahl der Minen in den unmittelbar anliegenden Zellen zurück 
    int getState() const; //gibt den aktuellen Status der Zelle zurück (0 = closed, 1 = open, 2 = flag)

};

struct skoord{
    int x = 0;
    int y = 0;
};

class cBoard{
    private:
    int ysize = 0; //Größe des Spielfeldes in y Richtung (höhe)
    int xsize = 0; //Größe des Spielfeldes in x Richtung (breite)
    int numMines = 0; //Anzahl der Minen auf dem Feld
    std::mt19937 gen; //Zufallsgenerator für die Minenverteilung
    std::vector<std::vector<cCell>> grid; //Spielfeldmatrix
    cCell& getCellP(skoord p);  //gibt Referenz auf die Zelle an Pos. x,y zurück (privat)
    int cntNeighbourMines(skoord p) const; //gibt die Anzahl der Minen in Nachbarfelder zurück
    void neighboursLoop(); // Berechnet für alle Zellen die Zahl der Nachbarminen

    public:
    int newGame(int width, int height, int nMinen); //leert das Feld und setzt die Spielfeldgröße und Minenzahl; gibt 1 bei Feldgrößenerror und 2 bei Minenanzahlerror
    int getYsize() const; //gibt höhe des Spielfeldes
    int getXsize() const; //gibt breite des Spielfeldes
    int getNumMines() const; //gibt Minenanzahl des Spielfeldes
    bool inBounds(skoord p) const; //gibt TRUE zurück, wenn die Position der Zelle innerhalb des Spielfeldes
    const cCell& getCell(skoord p) const; //gibt Referenz auf die Zelle an Pos. x,y zurück
    std::vector<skoord> getNeighboursPos(skoord p) const; //gibt die Position der Nachbarzellen zurück
    int toggleFlagCell(skoord p); //schaltet die Flagge an Pos. x,y um; gibt bei ungültiger Eingabe 1 zurück, bei gültiger 0 und bei keiner änderung 2
    int setOpenCell(skoord p); //öffnet die Zelle an Pos. x,y; gibt bei ungültiger Eingabe 1 zurück, bei gültiger 0 und bei keiner änderung 2
    void placeMine(skoord p); //plaziert Mine auf Zelle mit Pos. x,y 
    void placeMineRnd(skoord safe); //plaziert Mine auf Zelle mit zufälliger Pos. via Fisher-Yates Algorithmus
    void setSeed(int s); //Setzt den Startwert des Zufallsgenerators


};

