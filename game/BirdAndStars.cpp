#ifndef BIRDSTARS_H
#define BIRDSTARS_H

#include <iostream>
#include<cstdio>
#include<conio.h>
#include<algorithm>
#include<windows.h>

#include "functions.h"
#include "structures.h"

//--------------------BIRD MOVES---------------------------------------------------------------------
bool handleInput(Bird &b, Config &cfg) {
    if (b.inTaxi) return false;
    if (!_kbhit()) return false;

    char c = _getch();
    //directions
    if (c == 'w' || c == 'W') { b.dy = -1; b.dx = 0;}
    if (c == 's' || c == 'S') { b.dy = 1;  b.dx = 0;}
    if (c == 'a' || c == 'A') { b.dx = -1; b.dy = 0;}
    if (c == 'd' || c == 'D') { b.dx = 1;  b.dy = 0;}

    if (c == 'p') b.speed++;
    if (c == 'o') b.speed--;

    if (b.speed < 1) b.speed = 1;
    if (b.speed > cfg.MaxSwallowSpeed) b.speed = cfg.MaxSwallowSpeed;

    if (c == 'q' || c == 'Q') return true;

    return false;
}

void birdPosition(Bird &b, Config &cfg) {
    b.prevX = b.x;
    b.prevY = b.y;

    if(b.inTaxi) {
        //moving to safe point
        if(b.x > 2) {
            b.x -= TAXI_SPEED;
            if (b.x < 2) b.x = 2;
        }
        if(b.x < 2) {
            b.x += TAXI_SPEED;
            if (b.x > 2) b.x = 2;
        }

        if(b.y > 2) {
            b.y -= TAXI_SPEED;
            if (b.y < 2) b.y = 2;
        }
        if(b.y < 2) {
            b.y += TAXI_SPEED;
            if (b.y > 2) b.y = 2;
        }

        if(b.x == 2 && b.y == 2) b.inTaxi = false;

        return;
    }

    b.x += b.dx * b.speed;
    b.y += b.dy * b.speed;

    if (b.x < 0) b.x = 0;
    if (b.x > cfg.BoardWidth - 5) b.x = cfg.BoardWidth - 5;

    if (b.y < 0) b.y = 0;
    if (b.y > cfg.BoardHeight - 3) b.y = cfg.BoardHeight - 3;
}


//------------------------------------BIRD DRAWING-------------------------------------------------------------------------
int birdColor(const Board &a, Config &cfg) {
    if (a.lives >= 3) return 10; //green
    if (a.lives == 2) return 14; //yellow
    if (a.lives == 1) return 13; //pink
    return 7; //white
}

void animateBird(int frameCounter, Bird &b) {
    bool changeWings = (frameCounter % 6 < 3);

    if (b.inTaxi) return;

    b.bird[1] = '@';
    
    if (changeWings) {
        b.bird[0] = '^';
        b.bird[2] = '^';
    } else {
        b.bird[0] = '-';
        b.bird[2] = '-';
    }
}

bool drawBird(int col, int row, int x, int y, char* bird, HANDLE h, Board &a, Config &cfg) {
    int color = birdColor(a, cfg);

    if (row != y) return false;
   
    if (col == x) { 
        SetConsoleTextAttribute(h, color);
        std::cout << bird[0]; 
        SetConsoleTextAttribute(h, 7);
        return true; 
    }
    
    if (col == x + 1) { 
        SetConsoleTextAttribute(h, color);
        std::cout << bird[1];  
        SetConsoleTextAttribute(h, 7);
        return true;
    }
    
    if (col == x + 2) { 
        SetConsoleTextAttribute(h, color);
        std::cout << bird[2]; 
        SetConsoleTextAttribute(h, 7);
        return true;
    }
    return false;
}

//---------------------------------STARS--------------------------------------------------------------------------------------

void allocateStars(Stars &s, Config &cfg) {
    s.stars = (StarProp*) malloc(sizeof(StarProp) * cfg.MaxStars);
    memset(s.stars, 0, sizeof(StarProp) * cfg.MaxStars);
}

//every star is unactive at first
void initStars(Stars &s, Config &cfg) {
    for (int i = 0; i < cfg.MaxStars; i++) {
        s.stars[i].active = false;
    }
}

void spawnStars(Config &cfg, Stars &s) {
    DWORD now = GetTickCount();
    if (now - s.lastStarTime < cfg.SpawnStars) return;
    s.lastStarTime = now;

    for (int i = 0; i < cfg.MaxStars; i++) {
        if (!s.stars[i].active) {
            s.stars[i].x = 1 + rand() % (cfg.BoardWidth - 3);
            s.stars[i].y = 0; //starts at upper line
            s.stars[i].speed = (rand() % 3 == 0) ? 2 : 1;
            s.stars[i].animation = rand() % 2;
            s.stars[i].active = true;
            return;
        }
    }
}

void activeStars(Config &cfg, Stars &s) {
    for (int i = 0; i < cfg.MaxStars; i++) {
        if (s.stars[i].active) {
            s.stars[i].y += s.stars[i].speed;
            if (s.stars[i].y > cfg.BoardHeight - 3) {
                s.stars[i].active = false;
            }
        }
    }
}

int minimum (int x, int y) {
    if (x > y) return y;
    else return x;
}
int maximum (int x, int y) {
    if (x > y) return x;
    else return y;
}

bool StarCollision (const StarProp &s, const Bird &b) {
    //star hitbox
    int starMinX = s.x;
    int starMaxX = s.x + 1;

    int starPrevY = s.y - s.speed;
    int starMinY = minimum(starPrevY, s.y);
    int starMaxY = maximum(starPrevY, s.y) + 1;

    //bird hitbox
    int birdMinX = minimum(b.prevX, b.x);
    int birdMaxX = maximum(b.prevX, b.x) + 2;

    int birdMinY = minimum(b.prevY, b.y);
    int birdMaxY = maximum(b.prevY, b.y);

    bool collisionX = (starMinX <= birdMaxX) && (starMaxX >= birdMinX);
    bool collisionY = (birdMaxY >= starMinY) && (birdMinY <= starMaxY);
    return collisionX && collisionY;
}

void updateStars(Board &a, Config &cfg, Bird &b, Stars &s, int frameCounter) {
    spawnStars(cfg, s);
    activeStars(cfg, s);

    for (int i = 0; i < cfg.MaxStars; i++) {
        if (!s.stars[i].active) continue;
        
        //stars gaining
        if (StarCollision(s.stars[i], b)) {
            s.stars[i].active = false;
            a.points++;
        }
        
    }
    //stars animation
    if (frameCounter % 3 == 0) {
        for (int i = 0; i < cfg.MaxStars; i++) {
            if (s.stars[i].active) {
                s.stars[i].animation = 1 - s.stars[i].animation;
            }
        }
    }
}

//---------------------------STAR DRAWING-----------------------------------------------------------------------------------
bool drawStar(int col, int row, HANDLE h, Stars &s, Board &a, Config &cfg) {
    for (int i = 0; i < cfg.MaxStars; i++) {
        if (!s.stars[i].active) continue;

        int sx = s.stars[i].x;
        int sy = s.stars[i].y;

        //if whole star fits
        bool fullyInside = (sx >= 0) && (sx + 1 < cfg.BoardWidth - 2) && (sy >= 0) && (sy + 1 < cfg.BoardHeight - 2);
        if (!fullyInside) continue; //not drawing the star

        int dx = col - sx;
        int dy = row - sy;

        if (dx >= 0 && dx <= 1 && dy >= 0 && dy <= 1) {
            char pixel;
            if (s.stars[i].animation == 0) pixel = (dx + dy == 0) ? '*' : '.'; 
            else pixel = (dx + dy == 1) ? '*' : '.';
            
            int color;
            int lifeLeft = cfg.BoardHeight - sy;

            if (lifeLeft < 8) color = 8; //grey
            else if (lifeLeft < 18) color = 9; //blue
            else color = 14; //yellow

            SetConsoleTextAttribute(h, color);
            std::cout << pixel;
            SetConsoleTextAttribute(h, 7);
            return true;
        }
    }
    return false;
}


#endif