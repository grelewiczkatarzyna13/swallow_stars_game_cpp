#ifndef HUNTERS_H
#define HUNTERS_H

#include <iostream>
#include<cstdio>
#include<conio.h>
#include<cmath>

#include "functions.h"
#include "structures.h"

void allocateHunters(Hunters &H, Config &cfg) {
    H.hunters = (HunterProp*) malloc(sizeof(HunterProp) * cfg.MaxHunters);
    memset(H.hunters, 0, sizeof(HunterProp) * cfg.MaxHunters);
}

void initHunters(Hunters &h, Config &cfg) {

    for (int i = 0; i < cfg.MaxHunters; i++) {
        h.hunters[i].active = false;
        
        h.hunters[i].mode = 0; //chase mode
        h.hunters[i].pauseTime = 0;
        h.hunters[i].wantedX = 0;
        h.hunters[i].wantedY = 0;
    }
}

void shapeHunters(int shapeNr, HunterProp &h){
   switch (shapeNr) {
    case 0:
        h.width = 1;
        h.height = 2;
        h.color = 10; //light green
        break;
    case 1:
        h.width = 1;
        h.height = 3;
        h.color = 12; //red
        break;
    case 2:
        h.width = 2;
        h.height = 1;
        h.color = 13; //pink
        break;
    case 3:
        h.width = 2;
        h.height = 2;
        h.color = 5; //purple
        break;
    case 4:
        h.width = 3;
        h.height = 1;
        h.color =12; //red
        break;
   }
}

void HuntersDirection(HunterProp &h, const Bird &b) {
    int vx = b.x - h.x;
    int vy = b.y - h.y;

    //horizontal direction
    if (vx > 0) h.dx = 1;
    else if (vx < 0) h.dx = -1;
    else h.dx = 0;

    //vertical direction
    if (vy > 0) h.dy = 1;
    else if (vy < 0) h.dy = -1;
    else h.dy = 0;
}

int moreHunters(int timing, Config &cfg) {
    if (timing < 20) return cfg.MaxHunters / 4;
    if (timing < 40) return cfg.MaxHunters / 2;
    if (timing < 60) return (3*cfg.MaxHunters) / 4;
    return cfg.MaxHunters;
}
int countActiveHunters(Hunters &h, Config &cfg) {
    int count = 0;
    for (int i = 0; i < cfg.MaxHunters; i++) {
        if(h.hunters[i].active) count++;
    }
    return count;
}

bool ifHunterCanBeSpawned (Hunters &h, Config &cfg, int timing) {
    DWORD now = GetTickCount();
    if (now - h.lastHunterTime < cfg.SpawnHunters) return false;

    //limitation, depending on game time
    int maxAllowed = moreHunters(timing, cfg);
    int active = countActiveHunters(h, cfg);
    if(active >= maxAllowed) return false;
    
    h.lastHunterTime = now;
    return true;
}

void SpawnHunters(Hunters &h, Bird &b, Config &cfg, int timing) {
    if (!ifHunterCanBeSpawned(h, cfg, timing)) return;
    
    for (int i = 0; i < cfg.MaxHunters; i++) {
        if (!h.hunters[i].active) {
            int shapeNr = rand() % 5;
            shapeHunters(shapeNr, h.hunters[i]);
            
            int edge = rand() % 4;
            // 0-left, 1-right, 2-up, 3-down - corners
            if(edge == 0) {
                h.hunters[i].x = 0;
                h.hunters[i].y = rand() % (cfg.BoardHeight - h.hunters[i].height);
            } 
            if(edge == 1) {
                h.hunters[i].x = cfg.BoardWidth - 2 - h.hunters[i].width;
                h.hunters[i].y = rand() % (cfg.BoardHeight - h.hunters[i].height);
            }
            if(edge == 2) {
                h.hunters[i].x = rand() % (cfg.BoardWidth - h.hunters[i].width);
                h.hunters[i].y = 1;
            }
            if(edge == 3) {
                h.hunters[i].x = rand() % (cfg.BoardWidth - h.hunters[i].width);
                h.hunters[i].y = cfg.BoardHeight - h.hunters[i].height;
            }

            //bounces escalating during time
            int base = rand() % (cfg.MaxHunterBounces + 1);
            int bonus = timing / 20;
            h.hunters[i].bouncesLeft = base + bonus;

            h.hunters[i].active = true;
            h.hunters[i].mode = 0;

            if (rand() % 100 < DASH_HUNTER_CHANCE) {
                h.hunters[i].directionMechanism = 1; 
            } else {
                h.hunters[i].directionMechanism = 0; 
            }
            HuntersDirection(h.hunters[i], b);

            return;
        }
    }
}

void hunterBounce(HunterProp &h, Config &cfg) {
    //touching left wall
    if(h.x < 0) {
        h.x = 1;
        h.dx = -h.dx;
        h.bouncesLeft --;
    }
    //touching right wall
    if(h.x + h.width - 1 > cfg.BoardWidth - 3) {
        h.x = (cfg.BoardWidth - 3) - (h.width -1);
        h.dx = -h.dx;
        h.bouncesLeft --;
    }
    //touching upper wall
    if(h.y < 0) {
        h.y = 0;
        h.dy = -h.dy;
        h.bouncesLeft --;
    }
    //touching bottom wall
    if(h.y + h.height - 1 > cfg.BoardHeight - 3) {
        h.y = (cfg.BoardHeight - 3) - (h.height - 1);
        h.dy = -h.dy;
        h.bouncesLeft --;
    }
    //no more bounces available
    if (h.bouncesLeft < 0) h.active = false;
}


bool huntersCollision(const HunterProp &h, const Bird &b) {
    int hMinX = h.x;
    int hMaxX = h.x + h.width - 1;

    int hMinY = h.y;
    int hMaxY = h.y + h.height -1;

    int bMinX = minimum(b.prevX, b.x);
    int bMaxX = maximum(b.prevX, b.x) + 2;

    int bMinY = minimum(b.prevY, b.y);
    int bMaxY = maximum(b.prevY, b.y);

    bool collisionX = (hMinX <= bMaxX) && (hMaxX >= bMinX);
    bool collisionY = (hMinY <= bMaxY) && (hMaxY >= bMinY);

    return collisionX && collisionY;
}

bool willMissSwallow(HunterProp &h, Bird &b){
    int diffX = b.x - h.x;
    int diffY = b.y - h.y;
   
    if(diffX > 0 && h.dx < 0) return true; //ptak po prawej a hunter w lewo
    if(diffX < 0 && h.dx > 0) return true; //ptak po lewej a hunter w prawo
    
    if(diffY > 0 && h.dy < 0) return true; //ptak na dole a hunter w góre
    if(diffY < 0 && h.dy > 0) return true; //ptak u góry a hunter w dół
    
    else return false;
} 

void dashAtBird(HunterProp &h, Bird &b) {
   if (h.x < h.wantedX) {
        h.x += HUNTER_DASH_SPEED;
        if (h.x > h.wantedX) h.x = h.wantedX;
    } 
    else if (h.x > h.wantedX) {
        h.x -= HUNTER_DASH_SPEED;
        if (h.x < h.wantedX) h.x = h.wantedX;
    }

    if (h.y < h.wantedY) {
        h.y += HUNTER_DASH_SPEED;
        if (h.y > h.wantedY) h.y = h.wantedY;
    } 
    else if (h.y > h.wantedY) {
        h.y -= HUNTER_DASH_SPEED;
        if (h.y < h.wantedY) h.y = h.wantedY;
    }
}

void updateHunters(Hunters &h, Bird &b, Board &a, Config &cfg, int timing) {
    SpawnHunters(h, b, cfg, timing);

    for (int i = 0; i < cfg.MaxHunters; i++) {
        if (!h.hunters[i].active) continue;

        HunterProp &hh = h.hunters[i];
        
        if(huntersCollision(hh, b)) {
            if(b.inTaxi) continue;
            else {
                a.lives --;
                hh.active = false; //hunter dissapears
                hh.mode = 0; //reset
                continue; 
            }  
        }
       
        // CHASE mode
        if(hh.mode == 0) {
            hh.x += hh.dx; //move normally
            hh.y += hh.dy;
            hunterBounce(hh, cfg);

            if(hh.directionMechanism == 1) {
                if(rand() % 15 == 0) {
                    if(willMissSwallow(hh, b)) {
                        hh.mode = 1; 
                        hh.pauseTime = HUNTER_PAUSE_TIME;
                    }    
                } 
            }
        }

        // PAUSE mode
        else if(hh.mode == 1) { 
            hh.pauseTime --;
            if (hh.pauseTime <= 0) {
                hh.mode = 2;
                
                hh.wantedX = b.x;
                hh.wantedY = b.y;
            }
        }

        // DASH mode
        else if(hh.mode == 2) {
            dashAtBird(hh, b);

            hunterBounce(hh, cfg);
            if(huntersCollision(hh, b)) {
                if(b.inTaxi) hh.mode = 0;
                else {
                    a.lives --;
                    hh.active = false; //hunter dissapears
                    hh.mode = 0; //reset  
                } 
            }

            if(hh.x == hh.wantedX && hh.y == hh.wantedY) {
                hh.mode = 0;
                HuntersDirection(hh, b); // new direction
            }
        }
    
    }

}


//-----------------HUNTER DRAWING-----------------------------------------------------------------
bool drawHunter (int col, int row, HANDLE h, Hunters &H, Config &cfg) {
    for (int i = 0; i< cfg.MaxHunters; i++) {
        if (row < H.hunters[i].y || row >= H.hunters[i].y + H.hunters[i].height) continue;
        if(!H.hunters[i].active) continue;

        int hx = H.hunters[i].x;
        int hy = H.hunters[i].y;
        int wid = H.hunters[i].width;
        int hei = H.hunters[i].height;

        //check if hunter fits on the board
        bool fullyInside = (hx >= 0) && (hx + wid <= cfg.BoardWidth - 2) && (hy >= 0) && (hy + hei <= cfg.BoardHeight - 2);
        if (!fullyInside) continue;

        int dx = col - hx;
        int dy = row - hy;

        if (dx >= 0 && dx < wid && dy >= 0 && dy < hei) {
            SetConsoleTextAttribute(h, H.hunters[i].color);
            if(dx == 0 && dy == 0) {
                int digit = maximum(0, H.hunters[i].bouncesLeft); //counter - how many bounces
                if(digit > 9) digit = 9; //max one digit
                std:: cout << char('0' + digit);
            }
            else std::cout << "#";
            SetConsoleTextAttribute(h, 7);
            return true;
        }
    } 
    return false;
}


#endif
