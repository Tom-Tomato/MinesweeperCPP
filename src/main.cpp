#include <raylib.h>
#include "ui/ui.h"
#include "common/values.h"
#include <iostream>


int main(){

    //Fenster Öffnen mit Namen "Minesweeper" (größex, größey, name)
    InitWindow(windowx, windowy, "Minesweeper");
    //FPS setzen auf 30 Frames per Second
    SetTargetFPS(30);

    //initalisiert mauszeiger koordinaten:

    int mx = 0;
    int my = 0;
    int m_on_board = 0;

    //UI vor dem ersten Move
    
    


    //Game Loop startet hier:
    while(WindowShouldClose() == false)             //checkt ob X oder [esc] gedrückt wird
        {
            //1. Event Handling





            //Mauskoordinaten einholen
            mx = GetMouseX();
            my = GetMouseY();
            //Prüfe ob Maus im Spielfeld ist
            if (mx > ltcx && mx < (ltcx+boardsizex) && my > ltcy && my < (ltcy + boardsizey)) {
                m_on_board = 1;
                std::cout<<"on board\n";
            }
            //Maus ist außerhalb:
            else {
                m_on_board = 0;
                std::cout<<"off board\n";
            }

            //aktuelles Feld bestimmen
            int mcurrentx, mcurrenty;
                //Berechne Kästchen x/y
                if(m_on_board>0){
                    mcurrentx = (mx-ltcx)/(boardsizex/fieldsx);
                    mcurrenty = (my-ltcy)/(boardsizey/fieldsy);
                    std::cout<<"("<<mcurrentx<<"/"<<mcurrenty<<")\n";
                }
            
                
            //2. Data
            
            




            //3. ui
            BeginDrawing();

            //Grundstruktur
                // Spielfeld erstellen            
                ui_init_background(fieldsx, fieldsy);
                std::cout << "INIT BACKGROUND\n";
                ui_dialog(10);
                


            //

            //Highlighted das Feld, auf welches gerade mit der Maus gezeigt wird:
            if(m_on_board)ui_highlight_pointed_field(fieldsx, fieldsy, mcurrentx, mcurrenty);

            //Feld aufdecken
            if(m_on_board && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                ui_reveal(fieldsx, fieldsy, mcurrentx, mcurrenty, 2);
            }

            //Flagge
                
            if(m_on_board && IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)){
                ui_flag(fieldsx, fieldsy, mcurrentx, mcurrenty);
            }
        

            EndDrawing();


        }



    //Fenster Schließen
    CloseWindow();
    return 0;

}