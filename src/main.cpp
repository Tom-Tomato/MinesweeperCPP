#include <raylib.h>
#include "ui/ui.h"
#include <iostream>


int main(){

    


    //Fenster Öffnen mit Namen "Minesweeper" (größex, größey, name)
    InitWindow(windowx, windowy, "Minesweeper");
    //FPS setzen auf 30 Frames per Second
    SetTargetFPS(30);


   

    //Game Loop startet hier:
    while(WindowShouldClose() == false)             //checkt ob X oder [esc] gedrückt wird
        {
            //1. Event Handling (Johannes) // USER INPUT, verarbeitung von Events z.B. Bombe gedrückt, Spiel gewonnen etc., erstes Feld aufgedeckt

            std::cout <<"Hallo Welt";

            //2. Data (Paul) //ÄNDERN der Daten von Variablen


            //3. ui
            BeginDrawing();

            //Spielfeld erstellen, Grundstruktur aufsetzen
            
            //ui_init_background(20, 20); 
            
            
            EndDrawing();


        }



    //Fenster Schließen
    CloseWindow();
    return 0;

}