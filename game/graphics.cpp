#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <iostream>
#include<cstdio>
#include <conio.h>

#include "functions.h"
#include "structures.h"


//-------CONSOLE AND CURSOR SETTINGS--------------------------------------------------------------------
void consoleSettings() {
    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.dwSize = 1;
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
}

void clearScreen() {
    COORD pos = { 0, 0 };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
} 


//------------------GAME DRAWING--------------------------------------------------------------------------
void drawTopAndDownBorder(HANDLE h, Config &cfg) {
    SetConsoleTextAttribute(h, 9); //blue
    std::cout << "+";
    for (int i = 0; i < cfg.BoardWidth - 2; i++) std::cout << "-";
    std::cout << "+\n";
    SetConsoleTextAttribute(h, 7); //white
}

void drawLeftBorder(HANDLE h) {
    SetConsoleTextAttribute(h, 9); //blue
    std::cout << "|";
    SetConsoleTextAttribute(h, 7); //white
}

void drawRightBorder(HANDLE h) {
    SetConsoleTextAttribute(h, 9); //blue
    std::cout << "|\n";
    SetConsoleTextAttribute(h, 7); //white
}



void drawWorld(HANDLE h, Bird &b, Board &a, Stars &s, Hunters &H, Albatross &alb, Config &cfg) {
    drawTopAndDownBorder(h, cfg);

    for(int row = 0; row < cfg.BoardHeight - 2; row++) {
        drawLeftBorder(h);

        for (int col = 0; col < cfg.BoardWidth - 2; col++) {
            if(drawFog(col, h, a, cfg)) continue;
            if (drawBird(col, row, b.x, b.y, b.bird, h, a, cfg)) continue;
            if (drawHunter(col, row, h, H, cfg)) continue;
            if (drawAlbatross(col, row, h, alb)) continue;
            if (drawStar(col, row, h, s, a, cfg)) continue;
            std::cout << " ";
        }

        drawRightBorder(h);
    }

    drawTopAndDownBorder(h, cfg);
}


void drawStatusArea(Board& a, Bird& b, DWORD startTime, Config &cfg) {
    DWORD now = GetTickCount();
    int timePassed = (now - startTime) / 1000;
    int remainingTime = a.timeLimit - timePassed;

    if (remainingTime <= 0) a.timeLimit = 0;

    char timeFormat[10];
    sprintf_s(timeFormat, 10, "%02d:%02d", remainingTime/60, remainingTime%60);
    std::cout << "User: " << a.userName << " | " << "Level: " << a.levelChosen << " | " << "Score: " << a.points << "/" << cfg.StarGoal << " | " << "Speed: " << b.speed << " | " << "Lives: " << a.lives << " | " << "Time: " << timeFormat << "s";
    std::cout << "\n     Collect all stars and win!!!";
    if (a.levelChosen == 2) {
    std:: cout << "\n     Be aware of the fog...";
    std::cout << "\n     The configuration file being used: level2.txt";
    }
    else if (a.levelChosen == 1) {
        std::cout << "\n     The configuration file being used: level1.txt";
    }
    
}


//---------------ENTER THE GAME-------------------------------------------------------------------------
void printCentered(const std::string &text, int boardWidth) {
    int textLen = text.length();
    int space = (boardWidth - textLen) / 2;
    if (space < 0) space = 0;
    std::cout << std::string(space, ' ') << text << "\n";
}

void drawStartBorder(Board &a, HANDLE h, Config &cfg) {
    drawTopAndDownBorder(h, cfg);

    for (int y = 0; y < cfg.BoardHeight - 2; y++) {
        SetConsoleTextAttribute(h, 11); //light blue
        std::cout << "|";
        for (int x = 0; x < cfg.BoardWidth - 2; x++) std::cout << " ";
        std::cout << "|\n";
        SetConsoleTextAttribute(h, 7); //white
    }

    drawTopAndDownBorder(h, cfg);
}

void StartScreen(HANDLE h, Board &a, Config &cfg) {
    system("cls");
    drawStartBorder(a, h, cfg);

    int centerY = cfg.BoardHeight/2 - 3;
    COORD pos;

    SetConsoleTextAttribute(h, 11); //light blue
    pos.X = 1;
    pos.Y = centerY;
    SetConsoleCursorPosition(h, pos);
    printCentered("SWALLOW STARS", cfg.BoardWidth - 2);

    //submenu
    SetConsoleTextAttribute(h, 14); //yellow
    pos.Y = centerY + 2;
    SetConsoleCursorPosition(h, pos);
    printCentered("[P]  PLAY", cfg.BoardWidth - 2);
    SetConsoleTextAttribute(h, 7); //white

    while (true) {
        char c = _getch();
        if (c == 'p' || c == 'P') break;
    }
}

void chooseLevel(Config &cfg, HANDLE h, Board &a){
    system("cls");
    drawStartBorder(a, h, cfg);

    int centerY = cfg.BoardHeight/2 - 3;
    COORD pos;

    SetConsoleTextAttribute(h, 11); //light blue
    pos.X = 1;
    pos.Y = centerY;
    SetConsoleCursorPosition(h, pos);
    printCentered("SELECT LEVEL: ", cfg.BoardWidth - 2);

    //submenu
    SetConsoleTextAttribute(h, 14); //yellow
    pos.Y = centerY + 2;
    SetConsoleCursorPosition(h, pos);
    printCentered("[1] Easy level", cfg.BoardWidth - 2);

    pos.Y = centerY + 4;
    SetConsoleCursorPosition(h, pos);
    printCentered("[2] Hard, foggy level", cfg.BoardWidth - 2);
    SetConsoleTextAttribute(h, 7); //white

    while(true) {
        char choice = _getch();

        if (choice == '1') {
            loadConfig(cfg, "level1.txt");
            a.levelChosen = 1;
            break;
        }
        else if (choice == '2') {
            loadConfig(cfg, "level2.txt");
            a.levelChosen = 2;
            break;
        }
    }

    system("cls");
}

//------------------------GAME OVER-----------------------------------------------------------------------
bool GameOverScreen(HANDLE h, Board &a, Config &cfg, DWORD startTime) {
    prepareRanking(a, cfg, h, startTime);

    system("cls");
    drawStartBorder(a, h, cfg);

    int centerY = cfg.BoardHeight/2 - 4;

    COORD pos;
    pos.X = 1;
    pos.Y = centerY;

    SetConsoleTextAttribute(h, 13); //purple
    SetConsoleCursorPosition(h, pos);
    printCentered("GAME OVER", cfg.BoardWidth - 2);

    SetConsoleTextAttribute(h, 14); //yellow
    pos.Y = centerY + 3;
    SetConsoleCursorPosition(h, pos);
    printCentered("[R] Restart     [Q] Quit", cfg.BoardWidth - 2);
    SetConsoleTextAttribute(h, 7);
  
    while(true) {
        char c = _getch();
        //play again
        if (c == 'r' || c == 'R') return true;
        if (c == 'q' || c == 'Q') return false;
    }
}

bool TimeIsUpScreen(HANDLE h, Board &a, Config &cfg, DWORD startTime) {
    prepareRanking(a, cfg, h, startTime);

    system("cls");
    drawStartBorder(a, h, cfg);

    int centerY = cfg.BoardHeight/2 - 4;

    COORD pos;
    pos.X = 1;
    pos.Y = centerY;

    SetConsoleTextAttribute(h, 13); //purple
    SetConsoleCursorPosition(h, pos);
    printCentered("GAME OVER", cfg.BoardWidth - 2);

    pos.Y = centerY + 2;
    SetConsoleCursorPosition(h, pos);
    printCentered("Time is up :(", cfg.BoardWidth - 2);

    SetConsoleTextAttribute(h, 14); //yellow
    pos.Y = centerY + 4;
    SetConsoleCursorPosition(h, pos);
    printCentered("[R] Restart     [Q] Quit", cfg.BoardWidth - 2);
    SetConsoleTextAttribute(h, 7);
  
    while(true) {
        char c = _getch();
        //play again
        if (c == 'r' || c == 'R') return true;
        if (c == 'q' || c == 'Q') return false;
    }
}

bool NoMoreLivesScreen(HANDLE h, Board &a, Config &cfg, DWORD startTime) {
    prepareRanking(a, cfg, h, startTime);
    system("cls");
    drawStartBorder(a, h, cfg);

    int centerY = cfg.BoardHeight/2 - 4;

    COORD pos;
    pos.X = 1;
    pos.Y = centerY;

    SetConsoleTextAttribute(h, 13); //purple
    SetConsoleCursorPosition(h, pos);
    printCentered("GAME OVER", cfg.BoardWidth - 2);

    pos.Y = centerY + 2;
    SetConsoleCursorPosition(h, pos);
    printCentered("No more lives :(", cfg.BoardWidth - 2);

    SetConsoleTextAttribute(h, 14); //yellow
    pos.Y = centerY + 4;
    SetConsoleCursorPosition(h, pos);
    printCentered("[R] Restart     [Q] Quit", cfg.BoardWidth - 2);
    SetConsoleTextAttribute(h, 7);
  
    while(true) {
        char c = _getch();
        //play again
        if (c == 'r' || c == 'R') return true;
        if (c == 'q' || c == 'Q') return false;
    }
}

bool fogAttackedYouScreen(HANDLE h, Board &a, Config &cfg, DWORD startTime) {
    prepareRanking(a, cfg, h, startTime);
    system("cls");
    drawStartBorder(a, h, cfg);

    int centerY = cfg.BoardHeight/2 - 4;

    COORD pos;
    pos.X = 1;
    pos.Y = centerY;

    SetConsoleTextAttribute(h, 13); //purple
    SetConsoleCursorPosition(h, pos);
    printCentered("GAME OVER", cfg.BoardWidth - 2);

    pos.Y = centerY + 2;
    SetConsoleCursorPosition(h, pos);
    printCentered("The fog attacked you :(", cfg.BoardWidth - 2);

    SetConsoleTextAttribute(h, 14); //yellow
    pos.Y = centerY + 4;
    SetConsoleCursorPosition(h, pos);
    printCentered("[R] Restart     [Q] Quit", cfg.BoardWidth - 2);
    SetConsoleTextAttribute(h, 7);
  
    while(true) {
        char c = _getch();
        //play again
        if (c == 'r' || c == 'R') return true;
        if (c == 'q' || c == 'Q') return false;
    }
}

//---------------------WINNING SCREEN-------------------------------------------------------------------
bool WinningScreen(HANDLE h, Board &a, Config &cfg, DWORD startTime) {
    prepareRanking(a, cfg, h, startTime);
    system("cls");
    drawStartBorder(a, h, cfg);

    int centerY = cfg.BoardHeight / 2 - 4;

    COORD pos;
    pos.X = 1;
    pos.Y = centerY;

    SetConsoleTextAttribute(h, 13); //purple
    SetConsoleCursorPosition(h, pos);
    printCentered("YOU WON!", cfg.BoardWidth - 2);

    SetConsoleTextAttribute(h, 14); //yellow
    pos.Y = centerY + 3;
    SetConsoleCursorPosition(h, pos);
    printCentered("[R] Restart     [Q] Quit", cfg.BoardWidth - 2);
    SetConsoleTextAttribute(h, 7);
  
    while(true) {
        char c = _getch();
        //play again
        if (c == 'r' || c == 'R') return true;
        if (c == 'q' || c == 'Q') return false;
    }
}

//---------------------------------ASKING FOR USERS NAME----------------------------------------------
std::string UserName(Board &a, HANDLE h, Config &cfg) {
    system("cls");
    drawStartBorder(a, h, cfg);

    std::string name = "";
    COORD pos;

    int centerY = cfg.BoardHeight/2 - 2;
    pos.X = 1;
    pos.Y = centerY;
    SetConsoleCursorPosition(h, pos);
    SetConsoleTextAttribute(h, 14);
    printCentered("ENTER USER NAME: ", cfg.BoardWidth - 2);

    //place for user to write name
    pos.Y = centerY + 2;
    SetConsoleCursorPosition(h, pos);
    printCentered("", cfg.BoardWidth - 2); //blank line

    SetConsoleTextAttribute(h, 11);

    while(true) {
        char c = _getch();

        //if enter -> end
        if(c == 13 && name.length() > 0) break;
        //if backspace
        if(c == 8 && name.length() > 0) name.pop_back();
        //just numbers and digits
        else if (isalpha(c) || isdigit(c)) {
            if(name.length() < MAX_USER_NAME) name.push_back(c);
        }

        //text drawing
        pos.Y = centerY + 2;
        SetConsoleCursorPosition(h, pos);

        std::string show = "[ " + name + " ]";
        printCentered(show, cfg.BoardWidth - 2);
    }
    SetConsoleTextAttribute(h, 7);
    return name;
}

#endif