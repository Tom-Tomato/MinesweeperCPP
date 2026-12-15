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
    //Highlighters:
    Color color_pointed = {233, 216, 166, 40};

    Color color_unrevealed = {0, 95, 115, 255};
    Color color_revealedbg = {10, 147, 150, 255};
    Color color_revealed = {148, 210, 189, 255};
    Color color_numbers[4] = {
        { 155, 34, 38, 255 },   //ROT
        DARKPURPLE,     //dunkellila
        DARKBLUE,     //dunkelblau
        BLACK      //schwarz
    };







//UI Grundgerüst:

//Initialisiert Grundstruktur:
    void ui_init_background(int genfieldsx, int genfieldsy){

        //Rechteck für Hintergrund erstellen
        Rectangle rec_board_bg = 
        {
            static_cast<float>(ltcx),
            static_cast<float>(ltcy),
            static_cast<float>(boardsizex),
            static_cast<float>(boardsizey)
        };

        int ui_fieldsizex = boardsizex/genfieldsx;
        int ui_fieldsizey = boardsizey/genfieldsy;

        //Erstellt ein Spielfeld mit x * y Kästchen darauf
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
        //Zeichnen
            //Hintergrund:
                DrawRectangleRec(rec_board_bg, color_background);

            //Feld
                for(int x = 0; x < genfieldsx; x++)
                {
                    for(int y = 0; y < genfieldsy; y++)
                    {
                        DrawRectangleRec(ui_fields[x][y], color_unrevealed);
                    }
                }
    
    }


    
    //Hebt hervor auf welches Feld gerade gezeigt wird
    void ui_highlight_pointed_field(int countallfields_x, int countallfields_y, int x, int y){
        //Berechnet position der übergebenen koordinaten
        float fieldsizex = boardsizex/countallfields_x *1.0;
        float fieldsizey = boardsizey/countallfields_y *1.0;

        Rectangle rec_reveal = 
        {
        ltcx+x*fieldsizex, //startx
        ltcy+y*fieldsizey, //starty
        fieldsizex,         //breite in Anzeige
        fieldsizey          //höhe
        };

        DrawRectangleRec(rec_reveal, color_pointed);
    }


//Zeichnet ein offenes Feld ein
    void ui_reveal(int countallfields_x, int countallfields_y, int x, int y, int mine_count){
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

        //Hinteres Feld für 3D Effekt
        DrawRectangleRec(rec_reveal, color_revealedbg);

        rec_reveal.height -=2;
        rec_reveal.width -=2;
        //Vorderes Feld für Anzeige
        DrawRectangleRec(rec_reveal, color_revealed);

        //Beschriftung aufgedecktes Feld:

        //font setzen
        Font font_default = {0};
        
        //Auszugebenden Text generieren
        Color text_color = {255, 255, 255, 0};//durchsichtig
        const char* text = "0";
        int offset_divider = 5;
        switch (mine_count)
        {
        case 0:
            text = "0";
            offset_divider = 5;            
            break;

        case 1:
            text = "1";
            offset_divider = 3;
            text_color = color_numbers[0];
            break;

        case 2:
            text = "2";
            offset_divider = 4;
            text_color = color_numbers[0];
            break;
        case 3:
            text = "3";
            offset_divider = 5;
            text_color = color_numbers[1];
            break;

        case 4:
            text = "4";
            offset_divider = 5;
            text_color = color_numbers[1];
            break;

        case 5:
            text = "5";
            offset_divider = 5;
            text_color = color_numbers[2];
            break;
        
        case 6:
            text = "6";
            offset_divider = 5;
            text_color = color_numbers[2];
            break;
        
        case 7:
            text = "7";
            offset_divider = 5;
            text_color = color_numbers[3];
            break;
        case 8:
            text = "8";
            offset_divider = 5;
            text_color = color_numbers[3];
            break;
        
        default:
            break;
        }
        //Text Maße bestimmen:
        // Vector2 text_size = MeasureTextEx(font_default, text, fieldsizey, 0);
        
        //mitte des feldes berechnen und in 2Dvector speichern
        float text_x = (rec_reveal.x + fieldsizex/offset_divider);
        float text_y = (rec_reveal.y);
        Vector2 text_position_middle = {text_x, text_y};


        DrawTextEx(font_default, text, text_position_middle, fieldsizey, 0, text_color);
        // DrawText(TextFormat("%d", mine_count), rec_reveal.x, rec_reveal.y, fieldsizey, WHITE);
    }


   
//Überschrift
    void ui_dialog(int mines_left){

        //Überschrift
            DrawText("Minesweeper", ltcx+60, ltcy - (ltcy - 15), ltcy-30, WHITE);

            DrawRectangle(20, 20, 200, 20, color_background);
            DrawText(TextFormat("Mines Left: %02i", mines_left), 20 ,20 ,20,WHITE);
            
    }

//Flagge setzen

    void ui_flag(int countallfields_x, int countallfields_y, int x, int y, Texture2D texture_flag){
        //Berechnet position der übergebenen koordinaten
        float fieldsizex = boardsizex/countallfields_x *1.0;
        float fieldsizey = boardsizey/countallfields_y *1.0;

        
        DrawTexture(texture_flag, ltcx + x*fieldsizex, ltcy + y*fieldsizey, WHITE);


    }

    

// //Ende Anzeigen

//     void ui_end_dialog(int state){
//         if(state == 1){
//             DrawRectangle(ltcx, ltcy, 200, 50, GREEN);
//             DrawText("Gewonnen", ltcx+10, ltcy+10, 30, BLACK);            
//         }
//         if(state == 0){
//             DrawRectangle(ltcx, ltcy, 200, 50, RED);
//             DrawText("Verloren", ltcx+10, ltcy+10, 30, BLACK);            
//         }
//     }

//Ende Anzeigen
    void ui_end_dialog(int state){
        Color rect_bg = GREEN;
        if(state == 0) rect_bg = RED;

        DrawRectangle(middlex-200, middley-50, 400, 100, rect_bg);
        if(state == 0){
            DrawText("Verloren", middlex-180, middley -40, 70 ,BLACK);
        }
        else
            DrawText("Gewonnen",  middlex-180, middley -40, 70 ,BLACK); 
        DrawText("Neues Spiel [A]", middlex-180, middley+30, 16, BLACK);

    }