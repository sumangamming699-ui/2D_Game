
#ifndef ASSETS_H
#define ASSETS_H

#include <SDL2/SDL.h>

extern SDL_Texture* background;
extern SDL_Texture* runFrames[8];
extern SDL_Texture* attackframe[10];
extern SDL_Texture* runback[8]; 
extern SDL_Texture* enemyrun[8];
extern SDL_Texture* attackback[10];
extern SDL_Texture* enemyrunback[8];
extern SDL_Texture* enemyattack[8]; 
extern SDL_Texture* enemyattackback[8]; 
   
bool LoadEnemyAttackBack(SDL_Renderer* renderer); 
bool LoadEnemyAttack(SDL_Renderer* renderer); 
bool LoadEnemyRun(SDL_Renderer* renderer);
bool LoadEnemyRunBack(SDL_Renderer* renderer);  
bool LoadAttackAssets(SDL_Renderer* renderer);
bool LoadRunBack(SDL_Renderer* renderer);  
bool LoadAssets(SDL_Renderer* renderer);
bool LoadAttackBack(SDL_Renderer* renderer);

void FreeEnemyAttackBack();  
void FreeEnemyAttack(); 
void FreeEnemyRunBack(); 
void FreeAttackBack(); 
void FreeRunBack(); 
void FreeAssets();
void FreeAttackFrames(); 
void FreeEnemyRun(); 
#endif
