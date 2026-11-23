#include <raylib.h>
#include <iostream>


//Wichtige Koordinaten:
    //größe des gesamten Bildschirms x
    int windowx = 1200;
    //größe des gesamten Bildschirms y
    int windowy = windowx*2/3;
    //Mitte des Fensters
    int middlex = windowx/2;
    int middley = windowy/2;
    //Größe der Spielfläche Quadratisch
    int boardsizex = windowy*3/4;
    int boardsizey = windowy*3/4;
    //left top corner Koordinaten
    int ltcx = middlex-boardsizex/2;
    int ltcy = middley-boardsizey/2;

//FARBEN
    //Hintergrund
    Color color_background = {0, 18, 25, 255};
    //Linien des Spielfelds
    Color color_lines = color_background;
    //{233, 216, 166, 255}; //das wäre beige

    Color color_unrevealed = {0, 95, 115, 255};
    Color color_revealedbg = {10, 147, 150, 255};
    Color color_revealed = {148, 210, 189, 255};
    







//UI Grundgerüst:

//Initialisiert Grundstruktur:
    void ui_init_background(int genfieldsx, int genfieldsy){

        //Zeichne Spielfeld Hintergrund, worauf später die Felder angeordnet sind
        Rectangle rec_board_bg = 
        {
            static_cast<float>(ltcx),
            static_cast<float>(ltcy), 
            static_cast<float>(boardsizex), 
            static_cast<float>(boardsizey)
        };
        
        //DrawRectangleRec(rec_board_bg, color_background);


        int ui_fieldsizex = boardsizex/genfieldsx;
        int ui_fieldsizey = boardsizey/genfieldsy;

        // //Zeichnet Linien horizontal, so viele wie y werte
        // for(int i = 0; i<=genfieldsy; i++)
        // {
        //     //Zeichnen von links nach rechts des spielfeldes, nach jeder iteration um fieldsizey nach unten verschoben
        //     DrawLine(ltcx, ltcy+i*ui_fieldsizey, ltcx+boardsizex,ltcy + i*ui_fieldsizey,color_lines);
        // }

        // //Zeichnet Linien vertikal, so viele wie x werte
        // for(int i = 0; i<=genfieldsx; i++)
        // {
        //     //Zeichnen von oben nach unten des spielfeldes, nach jeder iteration um fieldsizex nach rechts verschoben
        //     DrawLine(ltcx + i*ui_fieldsizex, ltcy, ltcx + i*ui_fieldsizex,ltcy+boardsizey,color_lines);
        // }


        //Rectangle Array erstellen und mit koordinaten bestücken
        //    x0----x1----x2...
        //y0
        //y1
        //y2
        //.
        //.
        //.

        Rectangle ui_fields[genfieldsx][genfieldsy];

        for(int x = 0; x < genfieldsx; x++)
        {
            for(int y = 0; y < genfieldsy; y++)
            {
                ui_fields[x][y]=
                {
                    static_cast<float>(ltcx+x*ui_fieldsizex),
                    static_cast<float>(ltcy+y*ui_fieldsizey),
                    static_cast<float>(ui_fieldsizex-2), 
                    static_cast<float>(ui_fieldsizey-2)
                };
            }
        }

        
        
        //Zeichnen der Felder
        for(int x = 0; x < genfieldsx; x++)
        
        {
            for(int y = 0; y < genfieldsy; y++)
           
            {
                DrawRectangleRec(ui_fields[x][y], color_unrevealed);
                
            }
        }


    }


    //Deckt felder auf

    void ui_reveal_(int countallfields_x, int countallfields_y, int x, int y){
        //Berechnet position der übergebenen koordinaten
        float fieldsizex = boardsizex/countallfields_x *1.0;
        float fieldsizey = boardsizey/countallfields_y *1.0;

        Rectangle rec_reveal = 
        {
        ltcx+x*fieldsizex, //startx
        ltcy+y*fieldsizey, //starty
        fieldsizex-2,         //breite in Anzeige
        fieldsizey-2          //höhe
        };

        DrawRectangleRec(rec_reveal, color_revealedbg);

        rec_reveal.height -=2;
        rec_reveal.width -=2;

        DrawRectangleRec(rec_reveal, color_revealed);
    }
            
        
    // //Zeichnen aller Felder zur statischen Anzeige im Programm
    // void reveal_open_fields(int array[], int countfieldsx, int countfieldsy){
    //     for(int i = 0; i < countfieldsx; i++){
    //         for (int j = 0; j < countfieldsy; j++){
    //             //wert von x_value und y_value abrufen und dementsprechend zeichnen
    //             if (array[i+j*countfieldsy])
    //             {
    //                 ui_reveal_(countfieldsx, countfieldsy, i, j);
    //             }
                
    //         }
    //     }
    // }
    

