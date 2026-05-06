#include <iostream>
#include <conio.h>
#include <windows.h>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <cstdio>
#include <cstring>

#include "structures.h"
#include "functions.h"



void loadConfig(Config &cfg, const char *fileName) {
    FILE *file = fopen(fileName, "r"); //read from file

    char key[50];
    int value;

    while (fscanf(file, "%s %d", key, &value) != EOF) {
        
        if (strcmp(key, "BOARD_WIDTH") == 0) cfg.BoardWidth = value; 
        else if (strcmp(key, "BOARD_HEIGHT") == 0) cfg.BoardHeight = value;
        else if (strcmp(key, "MAX_SWALLOW_SPEED") == 0) cfg.MaxSwallowSpeed = value;
        else if (strcmp(key, "MAX_STARS") == 0) cfg.MaxStars = value;
        else if (strcmp(key, "MAX_HUNTERS") == 0) cfg.MaxHunters = value;
        else if (strcmp(key, "SPAWN_STARS") == 0) cfg.SpawnStars = value;
        else if (strcmp(key, "SPAWN_HUNTERS") == 0) cfg.SpawnHunters = value;
        else if (strcmp(key, "MAX_HUNTER_BOUNCES") == 0) cfg.MaxHunterBounces = value;
        else if (strcmp(key, "SWALLOW_LIVES") == 0) cfg.SwallowLives = value;
        else if (strcmp(key, "TIME_LIMIT") == 0) cfg.TimeLimit = value;
        else if (strcmp(key, "STAR_GOAL") == 0) cfg.StarGoal = value;
        else if (strcmp(key, "FOG_MODE") == 0) cfg.FogMode = value;
    }
    fclose(file);
}

void cleanupMemory(Stars &s, Hunters &H) {
    if (s.stars != NULL) free(s.stars);
    if (H.hunters != NULL) free(H.hunters);
}

void setUpGame(HANDLE h, Board &a, Bird &b, Stars &s, Hunters &H, Albatross &alb, Config &cfg) {
    consoleSettings();

    loadConfig(cfg, "level1.txt"); 

    allocateHunters(H, cfg);
    allocateStars(s, cfg);
    
    s.lastStarTime = GetTickCount();
    H.lastHunterTime = GetTickCount();

    StartScreen(h, a, cfg);
    chooseLevel(cfg, h, a);

    a.lives = cfg.SwallowLives;
    a.timeLimit = cfg.TimeLimit;
    a.fogprogress = 0;

    a.userName = UserName(a, h, cfg);

    srand(time(NULL));
    initStars(s, cfg);
    initHunters(H, cfg);
    initAlbatross(alb);  
}


void GameLoop(HANDLE h) {
    Board a;
    Bird b;
    Stars s;
    Hunters H;
    Albatross alb;
    Config cfg;

    setUpGame(h, a, b, s, H, alb, cfg);

    DWORD startTime = GetTickCount();
    int frameCounter = 0;

    bool restart = false;

    while (true) {
        DWORD now = GetTickCount();
        int timing = (now - startTime) / 1000;

        birdPosition(b, cfg);
        animateBird(frameCounter, b);

        //stars
        frameCounter++;
        updateStars(a, cfg, b, s, frameCounter);
        
        updateHunters(H, b, a, cfg, timing);

        updateAlbatross(alb, cfg, b);

        if(updateFog(a, cfg, b, frameCounter)){
            restart = fogAttackedYouScreen(h, a, cfg, startTime);
            break;
        }

        //loosing condition
        if (a.lives <= 0) {
            restart = NoMoreLivesScreen(h, a, cfg, startTime);
            break;
        }
        if (a.timeLimit <= 0) {
            restart = TimeIsUpScreen(h, a, cfg, startTime);
            break;
        }
        //winning condition
        if (a.points >= cfg.StarGoal) {
            restart = WinningScreen(h, a, cfg, startTime);
            break;
        }

        //q was used to quit the game`
        if (handleInput(b, cfg)) {
            restart = GameOverScreen(h, a, cfg, startTime);
            break;
        }

        clearScreen();
        drawWorld(h, b, a, s, H, alb, cfg);
        drawStatusArea(a, b, startTime, cfg); // down screen menu

        Sleep(5);
    }
    cleanupMemory(s, H);
    if (!restart) exit(0);
}



int main() {
  HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE); //color tools

  while(true) {
    GameLoop(h);
  }
    return 0;
}



