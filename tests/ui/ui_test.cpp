#include <raylib.h>
#include "ui.h"
#include "src/common/values.h"
#include <iostream>


int main(){

    


    //Fenster Öffnen mit Namen "Minesweeper" (größex, größey, name)
    InitWindow(windowx, windowy, "Minesweeper");
    //FPS setzen auf 30 Frames per Second
    SetTargetFPS(30);

    //initalisiert mauszeiger koordinaten:

    int mousex = 0;
    int mousey = 0;
    



    //Game Loop startet hier:
    while(WindowShouldClose() == false)             //checkt ob X oder [esc] gedrückt wird
        {
            //1. Event Handling

            mousex = GetMouseX();
            mousey = GetMouseY();

            int selectedx, selectedy;
            
            if (IsKeyPressed(MOUSE_BUTTON_LEFT)){
                selectedx = mousex;
                selectedy = mousey;
            }
                
            //2. Data

            
            //koordinaten berechnen (unfollständig) cursor offset von mitte berechnen und auf felder beziehen.
            //int x = ltcx + (boardsizex/fieldsx)*;


            //3. ui
            BeginDrawing();
            //Spielfeld erstellen, Grundstruktur aufsetzen
            ui_init_background(fieldsx, fieldsy); 
            


            ui_reveal_(fieldsx, fieldsy, 0, 0);



            EndDrawing();


        }



    //Fenster Schließen
    CloseWindow();
    return 0;

}