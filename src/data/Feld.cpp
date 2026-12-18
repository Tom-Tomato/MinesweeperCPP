#include "Feld.h"

bool cCell::toggleFlag(){ //wenn Zelle closed -> flag auf Zelle setzen; wenn auf Zelle flag -> Zelle closed setzen; keine Flag auf open Zelle möglich
    if(state == 0){
        state = 2;
        return true;
    }else if(state == 2){
        state = 0;
        return true;
    }
    return false;
}

bool cCell::setOpen(){ //wenn Zelle closed -> Zelle auf open setzen; bei Zelle mit Flag nicht möglich auf open zu setzen
    if(state == 0){
        state = 1;
        return true;
    }
    return false;
}

void cCell::setMine(){ //setzt Mine auf die Zelle
    mine = true;
}

void cCell::setNumNeighbours(int n){ //setzt numNeighbours auf die Anzahl der Minen in den unmittelbar anliegenden Zellen (n)
    numNeighbours = n;
}

bool cCell::getIsMine() const{ //gibt TRUE zurück, falls sich eine Mine auf der Zelle befindet
    return mine; 
}

int cCell::getNumNeighbours() const{ //gibt die Zahl der Minen in den unmittelbar anliegenden Zellen zurück 
    return numNeighbours;
}

int cCell::getState() const{ //gibt den aktuellen Status der Zelle zurück (0 = closed, 1 = open, 2 = flag)
    return state;
}

int cBoard::newGame(int width, int height, int nMinen){
    if(width < 1 || height < 1){  //nur Spielfelder mit Größe mind. 1x1 erlaubt, sonst error 1 (feldgröße)
        return 1;
    }
    if(nMinen >= width*height || nMinen < 0){    //prüft ob Minenzahl < Zellenanzahl, sonst error 2 (minenzahl)
        return 2;
    }
    grid.assign(height, std::vector<cCell> (width)); //Feld wird zurückgesetzt und neu mit Standardzellen befüllt

    ysize = height; //Werte an Attribute übergeben 
    xsize = width;
    numMines = nMinen;

    return 0;
}

int cBoard::getXsize() const{ //gibt die Breite des Spielfeldes zurück
    return xsize;
}

int cBoard::getYsize() const{ //gibt die Höhe des Spielfeldes zurück
    return ysize;
}

int cBoard::getNumMines() const{ //gibt die Anzahl der Minen auf dem Spielfeld zurück
    return numMines;
}

bool cBoard::inBounds(skoord p) const{ //gibt TRUE zurück, wenn die Position der Zelle innerhalb des Spielfeldes ist
    return p.x < xsize && p.y < ysize && p.x >= 0 && p.y >= 0;
}

cCell& cBoard::getCellP(skoord p){ //gibt Referenz auf die Zelle an Pos. x,y zurück (privat)
    return grid[p.y][p.x];
}

const cCell& cBoard::getCell(skoord p) const{  //gibt Referenz auf die Zelle an Pos. x,y zurück
    return grid[p.y][p.x];
}

std::vector<skoord> cBoard::getNeighboursPos(skoord p) const{ //gibt die Position der Nachbarzellen zurück
    std::vector<skoord> neighbours;
    skoord pos;
    for(int ky = -1; ky <= 1; ky++){ //Loop über alle Nachbarzellen 
        for(int kx = -1; kx <= 1; kx++){
            pos.x = p.x+kx;
            pos.y = p.y+ky;
            if(inBounds(pos) && !(pos.x == p.x && pos.y == p.y)){ //Prüfung ob inBounds und nicht die zentrale Zelle
                neighbours.push_back(pos);
            }
        }
    }
    return neighbours; 
}

int cBoard::toggleFlagCell(skoord p){ //schaltet die Flagge an Pos. x,y um; gibt bei ungültiger Eingabe 1 zurück, bei gültiger 0 und bei keiner änderung 2
    if(!inBounds(p)) return 1;
    if(getCellP(p).toggleFlag()) return 0;
    return 2;
}

int cBoard::setOpenCell(skoord p){ //öffnet die Zelle an Pos. x,y; gibt bei ungültiger Eingabe 1 zurück, bei gültiger 0 und bei keiner änderung 2
    if(!inBounds(p)) return 1;
    if(getCellP(p).setOpen()) return 0;
    return 2;
}

int cBoard::cntNeighbourMines(skoord p) const{ //gibt die Anzahl der Minen in Nachbarfelder zurück
    std::vector<skoord> neighbours = getNeighboursPos(p);
    int cnt = 0;
    for(int c = 0; c < size(neighbours); c++){ //alle Nachbarn auf Minen überprüfen 
        if(getCell(neighbours[c]).getIsMine()) cnt++; //erhöht cnt um 1 wenn auf der Zelle eine Mine ist 
    }
    return cnt;
}

void cBoard::setSeed(int s){ //Setzt den Startwert des Zufallsgenerators
    gen.seed(s);
}

void cBoard::placeMine(skoord p){ //plaziert Mine auf Zelle mit Pos. x,y (für Tests)
    getCellP(p).setMine();
    neighboursLoop(); //Zahlen neu berechnen, damit sie zur gesetzten Mine passen
}

void cBoard::neighboursLoop(){
    for(int y = 0; y < ysize; y++){
        for(int x = 0; x < xsize; x++){
            getCellP({x, y}).setNumNeighbours(cntNeighbourMines({x, y}));
        }   
    }
}

void cBoard::placeMineRnd(skoord safe){ //plaziert numMines Minen zufällig via Fisher-Yates; Zelle an Pos. safe bleibt frei
    std::vector<int> vec;
    skoord pos;
    int safeIndex = safe.y*xsize + safe.x; //Index der freizuhaltenden Zelle (Umkehrung von Zeile/Spalte)
    for(int n = 0; n < ysize*xsize; n++){ //Vektor mit allen Indizes außer dem der sicheren Zelle
        if(n != safeIndex) vec.push_back(n);
    }
    for(int i = 0; i < numMines; i++){ //Mischen der ersten n Elemente von vec (Mienenanzahl) -> erste n Elemente sind Minen
        std::uniform_int_distribution<int> dist(i, size(vec)-1);
        int val = dist(gen);
        int tmp = vec[i];
        vec[i] = vec[val];
        vec[val] = tmp;
    }
    for(int i = 0; i < numMines; i++){ //setzten der Minen auf die ersten, nun zufälligen, n Felder
        pos.y = vec[i]/xsize;
        pos.x = vec[i]%xsize;
        getCellP(pos).setMine(); //direkt setzen, damit nicht nach jeder Mine neu gezählt wird
    }
    neighboursLoop(); //loop um die Zahlen der Zellen zu setzen
}