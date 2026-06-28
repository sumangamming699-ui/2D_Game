#include <SDL2/SDL.h>
#include <iostream>
#include<SDL2/SDL_image.h>
#include"assets.h"
enum EnemyState{ 

            MOVING_RIGHT, MOVING_LEFT , ATTACKING_RIGHT, ATTACKING_LEFT}; 

             enum PlayerState { 
                         IDLE, 
                         MOVING, 
                         ATTACKING, 
                         SLIDING,
                         LEFT_FACE
};                         
int main(int argc, char* argv[])
{
const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 500; 
const int WORLD_WIDTH = 1920; 
const int WORLD_HEIGHT = 1080; 
const int PLAYER_SIZE = 120;
float PLAYER_SPEED = 1;
const int ENEMY_SPEED = 2; 
  
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        std::cout << "SDL_Init Error: " << SDL_GetError() << std::endl;
        return 1;
    }

    // Create window
    SDL_Window* window = SDL_CreateWindow(
        "My SDL Window",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        SCREEN_WIDTH, SCREEN_HEIGHT,
        SDL_WINDOW_SHOWN
    );


       SDL_Renderer* renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_ACCELERATED
    );
             
    if (!window)
    {
        std::cout << "SDL_CreateWindow Error: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }
      LoadEnemyAttack(renderer);
       LoadEnemyRunBack(renderer); 
      LoadEnemyAttackBack(renderer); 
      LoadAttackBack(renderer); 
    LoadEnemyRun(renderer); 
        LoadRunBack(renderer); 
        LoadAssets(renderer);
         LoadAttackAssets(renderer);
         SDL_Texture* Slide = IMG_LoadTexture(renderer , "png/Slide__000.png"
                 );
              
                   
           Uint32 hittime = 0; 
           bool hashit = false; 
          float playerX = 400.0f;     
          float playerY = 250.0f;
          float enemyX = 970.0f; 
          float enemyY = 540.0f;
          int x = 0; 
          int y = 0;   
          PlayerState state = IDLE; 
          EnemyState  enemystate; 
         SDL_Rect EnemyRect { (int)enemyX , (int)enemyY , 100, 100 };
         SDL_Rect display { 0 , 0 ,800  , 500};
          SDL_Rect camera{0 , 0 , 800 , 500}; 
          SDL_Rect enemyhpoutline{ 0 , 0 , 0 , 10};
          SDL_Rect playerhpoutline { 0 , 0 , SCREEN_WIDTH/4 , SCREEN_WIDTH/20};
          SDL_Rect EnemyScreen { 0 , 0 , 150 , 150 }; 
          int hp = SCREEN_WIDTH/4;
           int ehp = 75; 
            
                       
    // Event loop
    bool leftface = false; 
    bool running = true;
   
    SDL_Event event;
     int enemyattackframe = 0; 
     int enemylast = 0; 
     int enemyframe = 0; 
     int currentframe = 0; 
     int Attackframe = 0;  
    Uint32 lastframetime = 0;
    Uint32 lastframetimes =0; 
    bool SlideState = false;
    Uint32 slidetime = 0;  
    Uint32 lastsecond  = 0;    
    while (running)
    {
           
    Uint32 now = SDL_GetTicks(); 
        float delta = (now - lastsecond)/1000.0f;
                  lastsecond = now; 
        while (SDL_PollEvent(&event))
        { 
            if (event.type == SDL_QUIT)
                running = false;       

}
   const Uint8* keystate = SDL_GetKeyboardState(NULL);
   
    
     if(keystate[SDL_SCANCODE_C] && state!= SLIDING){
      
  state = SLIDING;
  playerX += PLAYER_SPEED * delta *150; 
  SlideState = true; 
   slidetime = now; }

 if( state == SLIDING) { 
     if( now - slidetime > 500) { 
           state = IDLE;  
           SlideState = false; 
       }
}  
    else if (keystate[SDL_SCANCODE_A]) {
          state =MOVING;
            
       playerX -=PLAYER_SPEED * delta * 150; 
         leftface = true; 
    }
    else if (keystate[SDL_SCANCODE_D]) {
        state = MOVING; 
        playerX +=PLAYER_SPEED * delta * 150; 
        leftface = false; 
    }
   else if (keystate[SDL_SCANCODE_W]) {
        state = MOVING; 
        playerY -=PLAYER_SPEED * delta * 150; 
    }
   else if (keystate[SDL_SCANCODE_S]) {
        state = MOVING;      
        playerY += PLAYER_SPEED * delta *150; 
    }
    else if(keystate[SDL_SCANCODE_F]){
      state = ATTACKING; 
      
      }
    else { 
              state = IDLE;
             
}        
   x = (int)playerX; 
  y = (int)playerY;
 
if(playerX >= WORLD_WIDTH - PLAYER_SIZE ) playerX = WORLD_WIDTH - PLAYER_SIZE; 
if( playerY >= WORLD_HEIGHT - PLAYER_SIZE) playerY = WORLD_HEIGHT - PLAYER_SIZE; 
if( playerX < 0 ) playerX = 0; 
if( playerY < 0 ) playerY =0;

  // camera management
camera.x = playerX + PLAYER_SIZE / 2 - camera.w / 2;
camera.y = playerY + PLAYER_SIZE / 2 - camera.h / 2;
if ( camera.x <= 0 ) camera.x = 0;
if ( camera.y <= 0 ) camera.y = 0;
if( camera.x + 800 >= 1920 ) camera.x = 1920-800;
if( camera.y + 500 >= 1080 ) camera.y = 1080 - 500;

// NEW: convert world position to screen position

SDL_Rect player{ x-camera.x , y-camera.y , PLAYER_SIZE , PLAYER_SIZE};  
SDL_Rect playerhp { 0 , 0 , hp  ,SCREEN_WIDTH/20}; 

//Enemy Management 
EnemyScreen.x =  (int)enemyX-camera.x;
EnemyScreen.y= (int)enemyY-camera.y;
    
  if((playerX > enemyX) && (!SDL_HasIntersection(&player , &EnemyScreen))){ enemyX += delta * 100; enemystate = MOVING_RIGHT;}
  if((playerX+50 < enemyX)&& (!SDL_HasIntersection(&player , &EnemyScreen)) ){ enemyX -= delta * 100; enemystate = MOVING_LEFT; }
  
  if((playerY < enemyY)&&(!SDL_HasIntersection(&player ,&EnemyScreen))){ enemyY -= delta * 100;enemystate = MOVING_RIGHT; }
  if((playerY  > enemyY)&&(!SDL_HasIntersection(&player , &EnemyScreen))) {enemyY += delta * 100; enemystate = MOVING_RIGHT;} 
  else if(SDL_HasIntersection(&player , &EnemyScreen)){ enemystate = ATTACKING_RIGHT;} 

Uint32 time = SDL_GetTicks(); 

SDL_Rect enemyhp { 0 , EnemyScreen.y , ehp , 10};
enemyhp.x = EnemyScreen.x+EnemyScreen.w/4;  

enemyhpoutline.x = EnemyScreen.x+EnemyScreen.w/4;
enemyhpoutline.y = EnemyScreen.y;
enemyhpoutline.w = EnemyScreen.w/2; 

   SDL_RenderClear(renderer);
           SDL_RenderCopy(renderer , background ,&camera  ,&display );            
 switch (enemystate)
{  
               case MOVING_RIGHT :  
                  if( time - enemylast > 100){ 
                      enemyframe++; 


                   if(enemyframe >=8){ enemyframe = 0; } 
                      enemylast = time;}
                      if(playerX+PLAYER_SIZE < enemyX) SDL_RenderCopy(renderer ,enemyrunback[enemyframe] ,NULL ,&EnemyScreen);
                     else  SDL_RenderCopy(renderer , enemyrun[enemyframe] , NULL , &EnemyScreen); 
                       break;  
             
               case ATTACKING_RIGHT: 
                       if(time - enemylast > 80){ 
                             enemyattackframe++;
                         if(enemyattackframe >= 8){ enemyattackframe = 0;hp -= 15;if(hp <= 0) running = false; } 
                        enemylast = time; }
                           
                  if (playerX < enemyX)SDL_RenderCopy(renderer , enemyattackback[enemyattackframe],NULL , &EnemyScreen);
                     else SDL_RenderCopy(renderer ,enemyattack[enemyattackframe] ,NULL ,&EnemyScreen);
                      break;          
                       } 
                    SDL_SetRenderDrawColor( renderer , 255 , 0 , 0 , 255);       
                   SDL_RenderFillRect( renderer , &enemyhp); 
                   SDL_RenderDrawRect( renderer , &enemyhpoutline);
 
                   SDL_SetRenderDrawColor(renderer , 150 , 152 , 146 , 250);
                    SDL_RenderFillRect(renderer , &playerhpoutline);
                   SDL_SetRenderDrawColor(renderer , 136 , 8 , 8 , 250); 
                    SDL_RenderFillRect(renderer , &playerhp);      

      switch (state){ 
                    case IDLE:
                              currentframe = 0;
                               Attackframe = 0; 
                            if(leftface) SDL_RenderCopy(renderer , runback[0] ,NULL, &player); 
                             
                            else SDL_RenderCopy(renderer ,runFrames[0] , NULL , &player);
                                           break;  
                    case MOVING:
                                 if( now - lastframetime >50 ) { 
                                         currentframe++; 
                                        if(currentframe >=8) currentframe = 0; 
                                        lastframetime = now;}
                               if(leftface) SDL_RenderCopy(renderer ,  runback[currentframe] , NULL , &player);  
                               else SDL_RenderCopy(renderer , runFrames[currentframe], NULL , &player); 
                                                break;
             
                     case ATTACKING:
                                        
                                    if(now - lastframetimes > 40){
                                         Attackframe ++; 
                                     if(Attackframe >=10){ Attackframe = 0;hashit = false; }
                                           lastframetimes = now;} 
                                      player.h += 20; 
                                      player.w += 20;
                                              
                               if(leftface) SDL_RenderCopy(renderer , attackback[Attackframe] , NULL ,&player);
                                                     
                                 else{ SDL_RenderCopy(renderer , attackframe[Attackframe] , NULL , &player);
                                           SDL_Rect attackrange{player.x ,player.y , player.w + player.w/4 ,player.h}; 
                                               if(SDL_HasIntersection(&attackrange , &EnemyScreen)
                                                    && (Attackframe == 9)
                                                    && (!hashit)
                                                    &&(now - hittime > 200)){
                                                        ehp -=5;
                                                             if(ehp <=0 ) ehp = 0; 
                                                         hashit = true; 
                                                          hittime = now;
                                                         }
                                                                                       } 
                                                                               
                                          break;
                 
                     case SLIDING:
                                  SDL_RenderCopy(renderer , Slide  , NULL , &player);
                    
                                                      
}    
                     SDL_RenderPresent(renderer);
 
    }                                            

    // Cleanup
     
     SDL_DestroyRenderer(renderer);
    FreeEnemyAttack();
    FreeEnemyAttackBack(); 
     FreeAssets();
     FreeAttackFrames();
    FreeRunBack();   
    FreeEnemyRun(); 
    FreeAttackBack(); 
    FreeEnemyRunBack(); 
 
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}

