#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h> 
#include "bibio.h"
#define FPS 60
#define FRAME_DELAY (1000 / FPS)
int windowWidth = 600 , windowHeight = 500 ;
TTF_Font *font = NULL ;
SDL_Renderer *renderer = NULL ;
int main(int argc, char *argv[])
{   
    srand(time(NULL));
    SDL_Window* window = NULL ;
    SDL_Color colors[] = {
        {205, 193, 180,255},  // 0
        {238, 228, 218, 255}, // 2
        {237, 224, 200, 255}, // 4
        {242, 177, 121, 255}, // 8
        {245, 149, 99, 255},  // 16
        {246, 124, 95, 255},  // 32
        {246, 94, 59, 255},   // 64
        {237, 207, 114, 255}, // 128
        {237, 204, 97, 255},  // 256
        {237, 200, 80, 255},  // 512
        {237, 197, 63, 255},  // 1024
        {237, 194, 46, 255},
        {0,0,0,255},
        {0,0,0,255} ,
        {0,0,0,255} ,
        {0,0,0,255} ,
        {0,0,0,255} ,
        {0,0,0,255} ,

         // 2048
};
    SDL_Texture* Game_Matrix = NULL ;
    SDL_Rect gameRect = {0,0,555,555} ;
    Mode ModePlay = HOME ;
    SDL_Event event ;
    int delay = 1000 , count = 0 ;
    int mat[4][4] , MachineMat[4][4];  RESET_Matrix(mat); RESET_Matrix(MachineMat) ;
    int CanMove = 1 ;
    int stop = 0 , score = 0 , possible , machineScore = 0 ;
    int isPause = 0 ;
    int tempJouer = 0 , count2 = 0;
    Initial_SDL(&window);
    font = TTF_OpenFont("arial.ttf",24) ;
    SDL_GetWindowSize(window,&windowWidth,&windowHeight);
    SDL_SetRenderDrawColor(renderer,255,255,255,255) ; // background color
    SDL_RenderClear(renderer);  // set background
    dessin_Logo(window);
    Button buttons[] = {
    {{(windowWidth-200)/2, windowHeight*0.2, 200, 50}, {200, 50, 50, 255}, "Player"},
    {{(windowWidth-200)/2, windowHeight*0.2+100, 200, 50}, {50, 50, 200, 255}, "Machine"}, 
    {{(windowWidth-200)/2, windowHeight*0.2+150, 200, 50}, {50, 200, 50, 255}, "Player vs Machine"},
    {{(windowWidth-200)/2, windowHeight*0.2+200, 200, 50}, {200, 200, 50, 255}, "Classement"},
    {{windowWidth-180, 10, 200, 50}, {200, 50, 50, 255}, "HOME"},
    {{windowWidth-180, 70, 200, 50}, {200, 50, 50, 255}, "PAUSE"},
    };
    
    personne personnes[5] = {{"amine",100,100},{"mohamed",200,200},{"ali",300,300},{"salah",400,400},{"khaled",500,500}} ;
    Dessin_Home(buttons) ;   
    int frameTime = 0; Uint32 frameStart;
    while (stop == 0)
    {
        frameStart = SDL_GetTicks(); // Temps de début de la frame
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                stop = 1;
            }
            else if(event.type == SDL_MOUSEBUTTONDOWN){
                int x = event.button.x , y = event.button.y ;
                if(ModePlay == HOME){
                    int state = isInsideButtons(buttons,4,x,y) ;
                    ModePlay =  state == -1 ? HOME : state ;
                    if(ModePlay==PLAYER){
                        count2 = SDL_GetTicks() ;
                        SDL_SetRenderDrawColor(renderer,255,255,255,255) ; // background color
                        SDL_RenderClear(renderer);  // set background
                        Affiche_ModePlayer(Mat_Texture(mat,windowWidth * 0.8,windowHeight,colors) , 0 , score);
                        RenderButton(buttons[4]);
                        RenderButton(buttons[5]);

                    }
                    if (ModePlay==MACHINE){
                        count2 = SDL_GetTicks() ;
                        SDL_SetRenderDrawColor(renderer,255,255,255,255) ; // background color
                        SDL_RenderClear(renderer);  // set background                        
                        Affiche_ModePlayer(Mat_Texture(mat,windowWidth * 0.8,windowHeight,colors) , 0 , score);
                        RenderButton(buttons[4]);
                        RenderButton(buttons[5]);
                        
                    }
                    if(ModePlay == PLAYERvsMACHIN){
                        count2 = SDL_GetTicks() ;
                        SDL_SetRenderDrawColor(renderer,255,255,255,255) ; // background color
                        SDL_RenderClear(renderer);  // set background
                        gameRect.x = windowWidth / 2 + 5 ;
                        gameRect.y = windowHeight * 0.2 ;
                        gameRect.w  = windowWidth / 2 - 5 ;
                        gameRect.h = windowHeight * 0.8 ;
                        SDL_RenderCopy(renderer,Mat_Texture(mat,windowWidth/2-5,windowHeight*0.8,colors),NULL,&gameRect);
                        RenderButton(buttons[4]);
                        RenderButton(buttons[5]);
                    }
                    
                }else{
                    if (isInsideButton(buttons[4],x,y)){
                        ModePlay = HOME ;
                        isPause = 0 ;
                        buttons[5].label = "Pause" ;
                        Dessin_Home(buttons) ;
                        //initialiser la matrice
                        RESET_Matrix(mat); RESET_Matrix(MachineMat) ;
                        score = 0 ; machineScore = 0  ;
                    }
                    else if (isInsideButton(buttons[5],x,y)){
                        if (isPause){
                            count2 = SDL_GetTicks() - tempJouer * 1000 ;
                            count = SDL_GetTicks() - tempJouer * 1000 ;
                            isPause = 0 ;
                            buttons[5].label = "Pause" ;
                        }
                        else{
                            isPause = 1 ;
                            buttons[5].label = "Resume" ;
                        }
                        RenderButton(buttons[5]);
                        
                        
                    }
                }
            }
            else if(event.type == SDL_KEYDOWN) {

                if(ModePlay == PLAYER && !isPause){
                    if (jeuTermine(mat)==0){
                        move(mat,event.key.keysym.sym,&score,&CanMove);
                        if(CanMove){
                            AjoutNombreAl(mat , CheckVide(mat)) ;
                            tempJouer = (SDL_GetTicks() - count)/1000 ;
                            Affiche_ModePlayer(Mat_Texture(mat,windowWidth * 0.8,windowHeight,colors) ,tempJouer ,score);
                        }
                    }
                }
                else if(ModePlay == PLAYERvsMACHIN && !isPause){
                    if(jeuTermine(mat)==0){
                        move(mat,event.key.keysym.sym,&score,&CanMove);
                        if(CanMove){
                            AjoutNombreAl(mat , CheckVide(mat)) ;
                            gameRect.x = windowWidth / 2 + 5 ;
                            SDL_RenderCopy(renderer,Mat_Texture(mat,windowWidth/2-5,windowHeight*0.8,colors),NULL,&gameRect);
                        }
                    }
                    
                }
            }
        }
        // Machine play after delay
        if((SDL_GetTicks() - count)>delay && ModePlay == MACHINE && !jeuTermine(mat) && !isPause){
            count = SDL_GetTicks() ;
            tempJouer = (SDL_GetTicks() - count2)/1000;
            move(mat,machine(mat , &CanMove) ,&score , &CanMove) ;
            AjoutNombreAl(mat , CheckVide(mat)) ;
            Affiche_ModePlayer(Mat_Texture(mat,windowWidth * 0.8,windowHeight,colors) ,tempJouer ,score);
            
        }
        else if(ModePlay == PLAYER && !isPause){
            if(jeuTermine(mat)==0){
                tempJouer = (SDL_GetTicks() - count2)/1000 ;
                Affiche_ModePlayer(Mat_Texture(mat,windowWidth * 0.8,windowHeight,colors) ,tempJouer ,score);
            }
            else{
                // afficher game over
            }
        }
        else if(ModePlay == PLAYERvsMACHIN  && !isPause){
            if(!jeuTermine(MachineMat)&& SDL_GetTicks() - count > delay){
                count = SDL_GetTicks() ;
                move(MachineMat,machine(MachineMat , &possible),&machineScore , &possible) ;
                AjoutNombreAl(MachineMat , CheckVide(mat)) ;
                gameRect.x = 0;
                SDL_RenderCopy(renderer,Mat_Texture(MachineMat,windowWidth/2-5,windowHeight*0.8,colors),NULL,&gameRect);
                SDL_RenderPresent(renderer);
                
            }
            if(!jeuTermine(mat) || !jeuTermine(MachineMat)){
                // ajouter le temps dans le mode joueur vs machine
                tempJouer = (SDL_GetTicks() - count2)/1000 ;
                Affiche_ScoresPlayerVsMachine(tempJouer ,score ,machineScore) ;
            }
            else{
                // afficher le gagnant
            }

            
        }
        else if(ModePlay == CLASSEMENT){
            // afficher le classement des cinque premiers
            AfficheClassement(personnes);
        }
        //display the window
        SDL_RenderPresent(renderer);
        // Calcul de la durée de la frame
        frameTime = SDL_GetTicks() - frameStart;
        // Attendre si la frame s'est terminée trop rapidement
        if (frameTime < FRAME_DELAY) {
            SDL_Delay(FRAME_DELAY - frameTime);
        }
            
    } 


    return fin(window,EXIT_SUCCESS) ;
}


