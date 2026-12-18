#include "Feld.h"
#include <cstdio>
#include <cstdlib>

static int failedTotal = 0;

//gibt das Ergebnis eines Testfalls aus und merkt sich Fehler
static void report(const char* id, const char* name, bool ok){
    std::printf("%-4s %-58s %s\n", id, name, ok ? "bestanden" : "FEHLGESCHLAGEN");
    if(!ok) failedTotal++;
}

//zaehlt alle Minen auf dem Feld
static int countMines(const cBoard& b){
    int m = 0;
    for(int y = 0; y < b.getYsize(); y++)
        for(int x = 0; x < b.getXsize(); x++)
            if(b.getCell({x, y}).getIsMine()) m++;
    return m;
}

//prueft fuer alle Zellen, ob die gespeicherte Zahl zu den Minen passt
static bool numbersCorrect(const cBoard& b){
    for(int y = 0; y < b.getYsize(); y++){
        for(int x = 0; x < b.getXsize(); x++){
            int c = 0;
            for(const skoord& n : b.getNeighboursPos({x, y}))
                if(b.getCell(n).getIsMine()) c++;
            if(c != b.getCell({x, y}).getNumNeighbours()) return false;
        }
    }
    return true;
}

//prueft, ob die Liste die Position p enthaelt
static bool contains(const std::vector<skoord>& v, skoord p){
    for(const skoord& q : v) if(q.x == p.x && q.y == p.y) return true;
    return false;
}

int main(){
    std::printf("Modultest Spielfeld\n");
    std::printf("------------------------------------------------------------------------------\n");

    //F1: newGame legt ein leeres, verdecktes Feld der richtigen Groesse an
    {
        cBoard b;
        bool ok = b.newGame(4, 3, 2) == 0 && b.getXsize() == 4 && b.getYsize() == 3 && b.getNumMines() == 2;
        for(int y = 0; y < 3; y++)
            for(int x = 0; x < 4; x++)
                ok = ok && !b.getCell({x, y}).getIsMine() && b.getCell({x, y}).getState() == 0;
        report("F1", "newGame(4,3,2): Groesse, Minenzahl, alle Zellen leer", ok);
    }

    //F2: ungueltige Werte werden abgelehnt, das alte Feld bleibt erhalten
    {
        cBoard b;
        b.newGame(5, 5, 3);
        bool ok = b.newGame(0, 5, 1) == 1 && b.newGame(5, -1, 1) == 1
               && b.newGame(3, 3, 9) == 2 && b.newGame(3, 3, -1) == 2
               && b.getXsize() == 5 && b.getYsize() == 5 && b.getNumMines() == 3;
        report("F2", "newGame mit ungueltigen Werten: Code 1/2, Feld unveraendert", ok);
    }

    //F3: inBounds an allen Grenzen, nicht quadratisches Feld
    {
        cBoard b;
        b.newGame(4, 3, 0);
        bool ok = b.inBounds({0, 0}) && b.inBounds({3, 2}) && b.inBounds({3, 0})
               && !b.inBounds({4, 0}) && !b.inBounds({0, 3}) && !b.inBounds({-1, 0}) && !b.inBounds({0, -1});
        report("F3", "inBounds auf 4x3: (3,2) gueltig, (4,0)/(0,3)/(-1,0) ungueltig", ok);
    }

    //F4: Nachbarn an Ecke, Rand, Mitte und im 1x1-Feld, Inhalt an der Ecke
    {
        cBoard b;
        b.newGame(3, 3, 0);
        bool ok = b.getNeighboursPos({1, 1}).size() == 8 && b.getNeighboursPos({0, 0}).size() == 3
               && b.getNeighboursPos({1, 0}).size() == 5;
        cBoard r;
        r.newGame(4, 3, 0);
        std::vector<skoord> n = r.getNeighboursPos({0, 0});
        ok = ok && n.size() == 3 && contains(n, {1, 0}) && contains(n, {0, 1}) && contains(n, {1, 1});
        cBoard e;
        e.newGame(1, 1, 0);
        ok = ok && e.getNeighboursPos({0, 0}).empty();
        report("F4", "getNeighboursPos: Mitte 8, Rand 5, Ecke 3 (Inhalt), 1x1 keine", ok);
    }

    //F5: Nachbarzahlen mit fester Mine, kein Zaehlen ueber den Zeilenrand
    {
        cBoard b;
        b.newGame(3, 3, 1);
        b.placeMine({2, 0});
        bool ok = b.getCell({1, 0}).getNumNeighbours() == 1 && b.getCell({1, 1}).getNumNeighbours() == 1
               && b.getCell({2, 1}).getNumNeighbours() == 1 && b.getCell({0, 1}).getNumNeighbours() == 0
               && b.getCell({0, 0}).getNumNeighbours() == 0;
        report("F5", "Mine auf (2,0): Nachbarn 1, (0,1) bleibt 0", ok);
    }

    //F6: Aufdecken und Flaggen mit Rueckgabecodes
    {
        cBoard b;
        b.newGame(3, 3, 0);
        bool ok = b.toggleFlagCell({0, 0}) == 0 && b.getCell({0, 0}).getState() == 2
               && b.setOpenCell({0, 0}) == 2 && b.getCell({0, 0}).getState() == 2   //Flagge schuetzt
               && b.toggleFlagCell({0, 0}) == 0 && b.getCell({0, 0}).getState() == 0
               && b.setOpenCell({0, 0}) == 0 && b.getCell({0, 0}).getState() == 1
               && b.setOpenCell({0, 0}) == 2                                         //schon offen
               && b.toggleFlagCell({0, 0}) == 2                                      //keine Flagge auf offener Zelle
               && b.setOpenCell({3, 0}) == 1 && b.toggleFlagCell({-1, 0}) == 1;      //ungueltige Position
        report("F6", "setOpenCell/toggleFlagCell: Zustaende und Codes 0/1/2", ok);
    }

    //F7: placeMineRnd setzt immer genau numMines Minen
    {
        bool ok = true;
        for(int s = 0; s < 2000 && ok; s++){
            cBoard b;
            b.newGame(10, 10, 14);
            b.setSeed(s);
            b.placeMineRnd({4, 4});
            ok = countMines(b) == 14;
        }
        report("F7", "10x10, 14 Minen, 2000 Startwerte: immer genau 14 Minen", ok);
    }

    //F8: erster Klick: die angeklickte Zelle ist nie eine Mine
    {
        bool ok = true;
        skoord clicks[] = {{0, 0}, {9, 0}, {0, 9}, {9, 9}, {5, 0}, {0, 5}, {4, 4}};
        for(skoord c : clicks){
            for(int s = 0; s < 1000 && ok; s++){
                cBoard b;
                b.newGame(10, 10, 14);
                b.setSeed(s);
                b.placeMineRnd(c);
                ok = !b.getCell(c).getIsMine() && countMines(b) == 14;
            }
        }
        report("F8", "Erster Klick (Ecken, Raender, Mitte): angeklickte Zelle nie Mine", ok);
    }

    //F9: zu viele Minen fuer die 3x3-Umgebung: nur die angeklickte Zelle bleibt frei
    {
        bool ok = true;
        for(int s = 0; s < 200 && ok; s++){
            cBoard b;
            b.newGame(4, 3, 11);
            b.setSeed(s);
            b.placeMineRnd({2, 1});
            for(int y = 0; y < 3; y++)
                for(int x = 0; x < 4; x++)
                    ok = ok && (b.getCell({x, y}).getIsMine() != (x == 2 && y == 1));
        }
        report("F9", "4x3 mit 11 Minen: alle Zellen ausser der angeklickten sind Minen", ok);
    }

    //F10: gleicher Startwert -> gleiche Verteilung, anderer Startwert -> andere Verteilung
    {
        cBoard a, b, c;
        a.newGame(10, 10, 14); a.setSeed(42); a.placeMineRnd({4, 4});
        b.newGame(10, 10, 14); b.setSeed(42); b.placeMineRnd({4, 4});
        c.newGame(10, 10, 14); c.setSeed(43); c.placeMineRnd({4, 4});
        bool same = true, differs = false;
        for(int y = 0; y < 10; y++){
            for(int x = 0; x < 10; x++){
                same = same && a.getCell({x, y}).getIsMine() == b.getCell({x, y}).getIsMine();
                differs = differs || a.getCell({x, y}).getIsMine() != c.getCell({x, y}).getIsMine();
            }
        }
        report("F10", "Startwert 42 zweimal gleich, Startwert 43 anders", same && differs);
    }

    //F11: gleichmaessige Verteilung auf die erlaubten Zellen
    {
        //4x4, Klick auf (0,0): 15 Zellen moeglich, je ca. 1600 Treffer
        int hits[16] = {0};
        const int runs = 24000;
        for(int s = 0; s < runs; s++){
            cBoard b;
            b.newGame(4, 4, 1);
            b.setSeed(s);
            b.placeMineRnd({0, 0});
            for(int y = 0; y < 4; y++)
                for(int x = 0; x < 4; x++)
                    if(b.getCell({x, y}).getIsMine()) hits[y*4 + x]++;
        }
        bool ok = hits[0] == 0;
        for(int i = 1; i < 16; i++){
            ok = ok && hits[i] > 1440 && hits[i] < 1760;    //Toleranz +-10 %
        }
        std::printf("     Treffer:");
        for(int i = 0; i < 16; i++) std::printf(" %d", hits[i]);
        std::printf("\n");
        report("F11", "4x4, 1 Mine, 24000 Laeufe: jede erlaubte Zelle ca. 1600-mal", ok);
    }

    //F12: Nachbarzahlen nach zufaelliger Verteilung stimmen fuer jede Zelle
    {
        bool ok = true;
        for(int s = 0; s < 500 && ok; s++){
            cBoard b;
            b.newGame(10, 10, 14);
            b.setSeed(s);
            b.placeMineRnd({s % 10, (s / 10) % 10});
            ok = numbersCorrect(b);
        }
        report("F12", "Nachbarzahlen nach Zufallsverteilung (500 Felder) korrekt", ok);
    }

    //F13: newGame nach einem Spiel setzt alles zurueck
    {
        cBoard b;
        b.newGame(10, 10, 14);
        b.setSeed(1);
        b.placeMineRnd({0, 0});
        b.setOpenCell({0, 0});
        b.toggleFlagCell({9, 9});
        b.newGame(5, 4, 3);
        bool ok = b.getXsize() == 5 && b.getYsize() == 4 && countMines(b) == 0;
        for(int y = 0; y < 4; y++)
            for(int x = 0; x < 5; x++)
                ok = ok && b.getCell({x, y}).getState() == 0 && b.getCell({x, y}).getNumNeighbours() == 0;
        report("F13", "Zweites newGame(5,4,3): keine Minen, alles verdeckt", ok);
    }

    std::printf("------------------------------------------------------------------------------\n");
    std::printf("%s\n", failedTotal == 0 ? "Alle Tests bestanden." : "Es sind Tests fehlgeschlagen.");
    return failedTotal == 0 ? 0 : 1;
}