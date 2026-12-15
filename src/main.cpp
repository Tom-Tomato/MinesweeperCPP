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

    
    InitAudioDevice();
    Sound loose = LoadSound("src/common/media/lose_sound.wav");
    Sound win = LoadSound("src/common/media/win_sound.wav");
    Music bg = LoadMusicStream("src/common/media/bg_sound.wav");
    

    //Texturen Laden:
    Image schwammal = LoadImage("src/common/media/schwammal.png");
        ImageResizeNN(&schwammal, boardsizex/fieldsx *1.0, boardsizey/fieldsy *1.0);
        Texture2D schwammal_texture = LoadTextureFromImage(schwammal);


    Image mine = LoadImage("src/common/media/mine.png");
        ImageResizeNN(&mine, boardsizex/fieldsx *1.0, boardsizey/fieldsy *1.0);
        Texture2D mine_texture = LoadTextureFromImage(mine);

    //Memory freigeben
        UnloadImage(schwammal);
        UnloadImage(mine);


    //initalisiert mauszeiger koordinaten:

    int mx = 0;
    int my = 0;
    int m_on_board = 0;

    //UI vor dem ersten Move
    cGame game;

    //Musik Initialisieren
    PlayMusicStream(bg);

    //Variable dass Win/Loose Sound nur einmal abgespielt wird:
    int dialog_end = 0;

    //Game Loop startet hier:
    while(WindowShouldClose() == false)             //checkt ob X oder [esc] gedrückt wird
        {
            //1. Event Handling
            
            //Musik abspielen
            UpdateMusicStream(bg);

            //Mauskoordinaten einholen
            mx = GetMouseX();
            my = GetMouseY();
            //Prüfe ob Maus im Spielfeld ist
            if (mx > ltcx && mx < (ltcx+boardsizex) && my > ltcy && my < (ltcy + boardsizey)) {
                m_on_board = 1;
                //std::cout<<"on board\n";
            }
            //Maus ist außerhalb:
            else {
                m_on_board = 0;
                //std::cout<<"off board\n";
            }

            //aktuelles Feld bestimmen hab ich geändert auf skoord und in den unteren Anweisungen der ui ergänzt, approved
            skoord field;
            field.x = 0;
            field.y = 0;
                //Berechne Kästchen x/y
                if(m_on_board>0){
                    field.x = (mx-ltcx)/(boardsizex/fieldsx);
                    field.y = (my-ltcy)/(boardsizey/fieldsy);
                    //std::cout<<"("<<field.x<<"/"<<field.y<<")\n";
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
            if (IsKeyPressed(KEY_A))
            {
                
                game.newGame();
                dialog_end = 0;
            }  
            




            //3. ui
            BeginDrawing();

            //Grundstruktur
                // Spielfeld erstellen            
                ui_init_background(fieldsx, fieldsy);
               //std::cout << "INIT BACKGROUND\n";
               ui_dialog(
                game.getMinesLeft() //anzahl minen
               );
                


            //

            //Highlighted das Feld, auf welches gerade mit der Maus gezeigt wird:
            if(m_on_board)ui_highlight_pointed_field(fieldsx, fieldsy, field.x,field.y);

            cBoard ui_board = game.get_Board();
            

            //Feld aufdecken
            for(int i = 0; i<fieldsx; i++){
                for(int k = 0; k<fieldsy; k++){

                    skoord current_coordinate = {i, k};
                    cCell current_cell = ui_board.getCell(current_coordinate);


                    if(current_cell.getState() == 2)
                    {
                        ui_flag(fieldsx, fieldsy, i, k, schwammal_texture);
                    }
                    else if(current_cell.getState() == 1 && !current_cell.getIsMine())
                    {
                        ui_reveal(fieldsx, fieldsy, i, k, current_cell.getNumNeighbours());
                    }
                    else if(current_cell.getState() == 1 && current_cell.getIsMine())
                    {
                        ui_flag(fieldsx, fieldsy, i, k, mine_texture);
                    }   
                    

                }
            }
        


            //Spielende anzeigen
            if(game.get_Status().won){
                if(dialog_end == 0) PlaySound(win);
                dialog_end = 1;
                ui_end_dialog(1);
                
            };

            if(game.get_Status().lost){
                if(dialog_end == 0) PlaySound(loose); 
                dialog_end = 1;               
                ui_end_dialog(0);
            }


            EndDrawing();


        }


    //Audio Entladen
    UnloadSound(win);
    UnloadSound(loose);
    UnloadMusicStream(bg);

    //Fenster Schließen
    CloseAudioDevice();
    CloseWindow();
    return 0;

}