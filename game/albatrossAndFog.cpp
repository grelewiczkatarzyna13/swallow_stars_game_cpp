#ifndef ALBATROSS_H
#define ALBATROSS_H

#include <iostream>
#include<cstdio>
#include<conio.h>

#include "functions.h"
#include "structures.h"

void initAlbatross(Albatross &alb) {
    alb.active = false;
    alb.lastSpawnTime = GetTickCount();
    alb.width = ALBATROS_WIDTH;
    alb.color = 11; // blue
}

bool albatrossCollision(Albatross &alb, Bird &b) {
    int AlMinX = alb.x;
    int AlMaxX = alb.x + alb.width - 1;
    int AlY = alb.y;

    int birdMinX = minimum(b.prevX, b.x);
    int birdMaxX = maximum(b.prevX, b.x) + 2;

    int birdMinY = minimum(b.prevY, b.y);
    int birdMaxY = maximum(b.prevY, b.y);

    bool collisionX = (AlMinX <= birdMaxX) && (AlMaxX >= birdMinX);
    bool collisionY = (birdMaxY >= AlY) && (birdMinY <= AlY);
    
    return collisionX && collisionY;
}

void updateAlbatross(Albatross &alb, Config &cfg, Bird &b) {
    DWORD now = GetTickCount();

    if(!alb.active) {
        if (now - alb.lastSpawnTime > ALBATROS_SPAWN_TIME) {
            alb.active = true;
            alb.y = 2 + rand() % (cfg.BoardHeight - 5);
            
            if(rand() % 2 == 0) {
                alb.x = 1;
                alb.dx = 1; //goes to right direction
            }
            else {
                alb.x = cfg.BoardWidth - 4;
                alb.dx = -1; //goes to left
            }

            alb.lastSpawnTime = now;
        }
    }
    else {
        alb.x += alb.dx;
        if (alb.x < 0 || alb.x > cfg.BoardWidth - 2) {
            alb.active = false;
            alb.lastSpawnTime = now;
        }
        
        if (albatrossCollision(alb, b)) {
            b.inTaxi = true;

            b.dx = 0;
            b.dy = 0;
            
            alb.active = false; 
            alb.lastSpawnTime = now;
        }
    }
}

bool drawAlbatross(int col, int row, HANDLE h, Albatross &alb) {
    if (!alb.active) return false;
    if (row != alb.y) return false;

    int dx = col - alb.x;
    
    if (dx >= 0 && dx < alb.width) {
        SetConsoleTextAttribute(h, alb.color);
        if (dx == 0) std::cout << "<";
        if (dx == 1) std::cout << "A";
        if (dx == 2) std::cout << ">";
        SetConsoleTextAttribute(h, 7);
        return true;
    }
    return false;
}

//------------------------FOG---------------------------------------------------------
bool updateFog(Board &a, Config &cfg, Bird &b, int frameCounter) {
    if (cfg.FogMode == 0) return false;

    if (frameCounter % 5 == 0) a.fogprogress += 1;

    int fogBorderX = cfg.BoardWidth - 2 - a.fogprogress;
    if(b.x >= fogBorderX){
        a.lives = 0;
        return true;
    } 
    return false;
}

bool drawFog(int col, HANDLE h, Board &a, Config &cfg) {
    if (cfg.FogMode == 0) return false;

    int fogStart = cfg.BoardWidth - 2 - a.fogprogress;

    if (col >= fogStart) {
        SetConsoleTextAttribute(h, 8); //grey
        std::cout << "#";
        SetConsoleTextAttribute(h, 7);
        return true;
    }
    return false;
}

#endif