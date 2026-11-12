#include <raylib.h>
#include "UI.h"
#include "values.h"

int main(){

    


    //Fenster Öffnen mit Namen "Minesweeper" (größex, größey, name)
    InitWindow(windowx, windowy, "Minesweeper");
    //FPS setzen auf 60 Frames per Second
    SetTargetFPS(60);


    //Game Loop startet hier:
    while(WindowShouldClose() == false)             //checkt ob X oder [esc] gedrückt wird
        {
            //1. Event Handling

            //2. Updating Position

            

           // IsMouseButtonDown(0)      Linksklick
           // IsMouseButtonDown(1)      Rechtsklick


            //3. Drawing
            BeginDrawing();


            ui_init_background(20, 20);
            
            
            
            
            
            
            EndDrawing();


        }



    //Fenster Schließen
    CloseWindow();
    return 0;

}