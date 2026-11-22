#include <raylib.h>
#include "ui.h"
#include "src/common/values.h"
#include <iostream>


int main(){

    //Fenster Öffnen mit Namen "Minesweeper" (größex, größey, name)
    InitWindow(windowx, windowy, "Minesweeper");
    //FPS setzen auf 60 Frames per Second
    SetTargetFPS(3);

    //initalisiert mauszeiger koordinaten:

    int mx = 0;
    int my = 0;
    int m_on_board = 0;

    //UI vor dem ersten Move
    


    //Game Loop startet hier:
    while(WindowShouldClose() == false)             //checkt ob X oder [esc] gedrückt wird
        {
            //1. Event Handling

            mx = GetMouseX();
            my = GetMouseY();

            if (mx > ltcx && mx < (ltcx+boardsizex) && my > ltcy && my < (ltcy + boardsizey)) {
                m_on_board = 1;
                std::cout<<"on board\n";
            }
            else {
                
                m_on_board = 0;
                std::cout<<"off board\n";
            }


            int selectedx, selectedy;
            
                //Berechne Kästchen x/y
                if(m_on_board>0){
                    selectedx = (mx-ltcx)/(boardsizex/fieldsx);
                    selectedy = (my-ltcy)/(boardsizey/fieldsy);
                    std::cout<<"("<<selectedx<<"/"<<selectedy<<")\n";
                }
            
                
            //2. Data
            
           
            

            //koordinaten berechnen (unfollständig) cursor offset von mitte berechnen und auf felder beziehen.
            //int x = ltcx + (boardsizex/fieldsx)*;


            //3. ui 
            BeginDrawing();
            // //Spielfeld erstellen, Grundstruktur aufsetzen
            // ui_init_background(fieldsx, fieldsy); 

            
            //Spielfeld erstellen, Grundstruktur aufsetzen
            ui_init_background(fieldsx, fieldsy); 

            
            if(m_on_board && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){


            ui_reveal_(fieldsx, fieldsy, selectedx, selectedy);
            }

            
            
            
            
            //funktioniert noch nicht :(
            //reveal_open_fields(x, fieldsx, fieldsy);


            EndDrawing();


        }



    //Fenster Schließen
    CloseWindow();
    return 0;

}