#include <raylib.h>
#include "ui/ui.h"
#include "common/values.h"
#include "event_handling/class_game.h"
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
    cGame game;
    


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

            //aktuelles Feld bestimmen hab ich geändert auf skoord und in den unteren Anweisungen der ui ergänzt
            skoord field;
            field.x = 0;
            field.y = 0;
                //Berechne Kästchen x/y
                if(m_on_board>0){
                    field.x = (mx-ltcx)/(boardsizex/fieldsx);
                    field.y = (my-ltcy)/(boardsizey/fieldsy);
                    std::cout<<"("<<field.x<<"/"<<field.y<<")\n";
                }
            
                
            //2.Data
            //Linksklick Feld öffnen
            if (m_on_board&&IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                game.reveal(field);
            }
            //Rechtsklick Falgge setzen
            if (m_on_board&&IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))
            {
                game.toogle_flag(field);
            }    
            //Startet neues Spiel
            if (m_on_board&&IsKeyPressed(KEY_A))
            {
                game.newGame();
            }  
            




            //3. ui
            BeginDrawing();

            //Grundstruktur
                // Spielfeld erstellen            
                ui_init_background(fieldsx, fieldsy);
               std::cout << "INIT BACKGROUND\n";
               ui_dialog(10);
                


            //

            //Highlighted das Feld, auf welches gerade mit der Maus gezeigt wird:
            if(m_on_board)ui_highlight_pointed_field(fieldsx, fieldsy, field.x,field.y);

            //Feld aufdecken
            if(m_on_board && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                ui_reveal(fieldsx, fieldsy, field.x, field.y, 2);
            }

            //Flagge
                
            if(m_on_board && IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))
            {
                ui_flag(fieldsx, fieldsy, field.x, field.y);
            }
        


            //Spielende anzeigen
            if(game.get_Status().won) //Text ui
            if(game.get_Status().lost) //Text ui


            EndDrawing();


        }



    //Fenster Schließen
    CloseWindow();
    return 0;

}