#ifndef STRUCTURES_H
#define STRUCTURES_H
# include <windows.h>

#define MAX_USER_NAME 10

#define DASH_HUNTER_CHANCE 50
#define HUNTER_PAUSE_TIME 5
#define HUNTER_DASH_SPEED 5

#define ALBATROS_WIDTH 3
#define ALBATROS_SPAWN_TIME 10000
#define TAXI_SPEED 8

#define MAX_RANKING_SPACES 5

struct Config {
    int BoardWidth;
    int BoardHeight;
    int MaxSwallowSpeed;
    int MaxStars;
    int MaxHunters;
    int SpawnStars;
    int SpawnHunters;
    int MaxHunterBounces;
    int SwallowLives;
    int TimeLimit;
    int StarGoal;
    int FogMode;
};

struct Board {
    int points = 0;
    std::string userName;
    int lives;
    int fogprogress;
    int timeLimit;
    int levelChosen;
};
struct Bird {
    int x = 10;
    int y = 5; //bird position
    int prevX = 10;
    int prevY = 5;
    int dx = 1; //going right by default
    int dy = 0; //direction
    int speed = 1;
    char bird[3] = { '>', '^', '>' };
    bool inTaxi = false;
};
struct StarProp {
    int x, y;
    int speed;
    bool active;
    int animation;
};
struct Stars {
    StarProp *stars;
    DWORD lastStarTime = 0; //remember the time of the last star
};  
struct HunterProp {
    int x, y;
    int dx, dy;
    int width, height;
    int bouncesLeft;
    bool active;
    char shape[3][3];
    int color;

    //missing the swallow
    int mode; //0: chase  1: pause   2: dash
    int pauseTime; //stops, after chasing the bird
    int wantedX, wantedY; //where he wants to go
    int directionMechanism;
};
struct Hunters {
    HunterProp *hunters;
    DWORD lastHunterTime = 0; //remember the time of last hunter
};


struct Albatross {
    int x, y;
    int width;
    int dx;
    bool active;
    DWORD lastSpawnTime;
    int color;
};

struct RankingScore {
    int score;
    char name[20];
};

#endif