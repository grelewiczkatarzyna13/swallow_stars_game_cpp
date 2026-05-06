#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include "structures.h"

void consoleSettings();
void clearScreen();

int minimum (int x, int y);
int maximum (int x, int y);

void loadConfig(Config &cfg, const char *fileName);
void GameLoop(HANDLE h);

//-------GAME DRAWING---------------
void drawTopAndDownBorder(HANDLE h, Config &cfg);
void drawLeftBorder(HANDLE h);
void drawRightBorder(HANDLE h);
void drawStartBorder(Board &a, HANDLE h, Config &cfg);
void printCentered(const std::string &text, int boardWidth);
int birdColor(const Board &a, Config &cfg);
bool drawBird(int col, int row, int x, int y, char* bird, HANDLE h, Board &a, Config &cfg);
bool drawStar(int col, int row, HANDLE h, Stars &s, Board &a, Config &cfg);
void drawWorld(HANDLE h, Bird &b, Board &a, Stars &s, Hunters &H, Albatross &alb, Config &cfg);
void drawStatusArea(Board& a, Bird& b, DWORD startTime, Config &cfg);
void StartScreen(HANDLE h, Board &a, Config &cfg);
bool GameOverScreen(HANDLE h, Board &a, Config &cfg, DWORD startTime);
bool TimeIsUpScreen(HANDLE h, Board &a, Config &cfg, DWORD startTime);
bool NoMoreLivesScreen(HANDLE h, Board &a, Config &cfg, DWORD startTime);
bool fogAttackedYouScreen(HANDLE h, Board &a, Config &cfg, DWORD startTime);
bool WinningScreen(HANDLE h, Board &a, Config &cfg, DWORD startTime);
std::string UserName(Board &a, HANDLE h, Config &cfg);
void chooseLevel(Config &cfg, HANDLE h, Board &a);

//----------BIRD MOVES -----------------
bool handleInput(Bird &b, Config &cfg);
void birdPosition(Bird &b, Config &cfg);
void animateBird(int frameCounter, Bird &b);

//------------STARS---------------------------
void initStars(Stars &s, Config &cfg);
void allocateStars(Stars &s, Config &cfg);
void spawnStars(Config &cfg, Stars &s);
void activeStars(Config &cfg, Stars &s);
bool StarCollision (const StarProp &s, const Bird &b);
void updateStars(Board &a, Config &cfg, Bird &b, Stars &s, int frameCounter);

//------------------HUNTERS-----------------------
void initHunters(Hunters &h, Config &cfg);
void allocateHunters(Hunters &H, Config &cfg);
void shapeHunters(int shapeNr, HunterProp &h);
void HuntersDirection(HunterProp &h, const Bird &b);
void SpawnHunters(Hunters &h, Bird &b, Config &cfg, int timing);
void hunterBounce(HunterProp &h, Config &cfg);
bool huntersCollision(const HunterProp &h, const Bird &b);
void updateHunters(Hunters &h, Bird &b, Board &a, Config &cfg, int timing);
bool drawHunter (int col, int row, HANDLE h, Hunters &H, Config &cfg);

//-------------------ALBATROSS--------------------------------------
void initAlbatross(Albatross &alb);
bool albatrossCollision(Albatross &alb, Bird &b);
void updateAlbatross(Albatross &alb, Config &cfg, Bird &b);
bool drawAlbatross(int col, int row, HANDLE h, Albatross &alb);
//FOG
bool updateFog(Board &a, Config &cfg, Bird &b, int frameCounter);
bool drawFog(int col, HANDLE h, Board &a, Config &cfg);

//------------------RANKING--------------------------------------
int calculateScore(Board &a, Config &cfg, int timeUsed);
void drawRanking(HANDLE h, Config &cfg, Board &a, int actualScore, int saveCount, RankingScore entry[]);
void prepareRanking(Board &a, Config &cfg, HANDLE h, DWORD startTime);

void cleanupMemory(Stars &s, Hunters &H);

#endif