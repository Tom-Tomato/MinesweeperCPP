#include <raylib.h>

int main(){

    //Window größen
    const int windowx = 1200;
    const int windowy = 800;

    //Mitte des Fensters
    int middlex = windowx/2;
    int middley = windowy/2;


    //Ball
    int ballx = middlex;
    int bally = middley;

    //FARBEN
    Color color_background = {0, 0, 50, 255};


    //Fenster Öffnen mit Namen "Minesweeper" (größex, größey, name)
    InitWindow(windowx, windowy, "Minesweeper");
    //FPS setzen auf 60 Frames per Second
    SetTargetFPS(60);


    //Game Loop startet hier:
    while(WindowShouldClose() == false)             //checkt ob X oder [esc] gedrückt wird
        {
            //1. Event Handling

            //2. Updating Position

            ballx += 3;


            //3. Drawing
            BeginDrawing();
            ClearBackground(color_background); //Initialisiert nächsten Frame neu
            DrawCircle(ballx, bally, 20, WHITE);
            
            

            
            
            EndDrawing();


        }



    //Fenster Schließen
    CloseWindow();
    return 0;

}