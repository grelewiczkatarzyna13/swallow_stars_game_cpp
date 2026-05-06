#ifndef RANKING_H
#define RANKING_H

#include <iostream>
#include<cstdio>
#include <conio.h>
#include <cstring>

#include "functions.h"
#include "structures.h"

int calculateScore(Board &a, Config &cfg, int timeUsed) {
    int extraLvlPoints;
    if (cfg.FogMode == 1) extraLvlPoints = 300;
    else extraLvlPoints = 0;

    int score = (a.points * 100) + (a.lives * 200) + extraLvlPoints;
    int timeBonus = (a.timeLimit - timeUsed) * 10;
    if (timeBonus < 0) timeBonus = 0;

    return score + timeBonus;
}

void drawRanking(HANDLE h, Config &cfg, Board &a, int actualScore, int saveCount, RankingScore entry[]) {
    system("cls");
    drawTopAndDownBorder(h, cfg);

    SetConsoleTextAttribute(h, 14); //yellow
    std::cout << "\n\n\n                ***PLAYERS RANKING*** \n\n";
    std::cout << "              Your Score: " << actualScore << "\n\n";

    SetConsoleTextAttribute(h, 11); //blue
    for(int i = 0; i < saveCount; i++) {
        std::cout << "              " << (i + 1) << ". " << entry[i].name << ".........." << entry[i].score << "\n";
    }
    SetConsoleTextAttribute(h, 7); //white

    for(int i = 0; i < cfg.BoardHeight - 10; i++) std::cout << "\n";
    drawTopAndDownBorder(h, cfg);  
    std::cout << "          Press any key to continue...";
    _getch();
}

void prepareRanking(Board &a, Config &cfg, HANDLE h, DWORD startTime) {
    const int TOPranking = MAX_RANKING_SPACES;

    RankingScore entry[6];
    int count = 0; //number of results loaded;

    //calculating score
    DWORD now = GetTickCount();
    int timeUsed = (now - startTime) / 1000;
    int actualScore = calculateScore(a, cfg, timeUsed);


    FILE *file = fopen("ranking.txt", "r");
    //read until file ends
    if (file != NULL) {
        while (count < TOPranking && fscanf(file, "%19s %d", entry[count].name, &entry[count].score) == 2) {
            count++;
        }
        fclose(file);
    }

    int i = 0;
    for ( ; i < 19 && i < a.userName.length(); i++) {
        entry[count].name[i] = a.userName[i];
    }
    entry[count].name[i] = '\0';
    entry[count].score = actualScore;
    count++;

    //sorting
    for (int step = 0; step < count - 1; step++) {
        for (int j = 0; j < count - step - 1; j++) {
            if (entry[j].score < entry[j+1].score) {
                //swapping
                RankingScore temp = entry[j];
                entry[j] = entry[j+1];
                entry[j+1] = temp;
            }
        }
    }

    //save to file
    int saveCount = (count < TOPranking) ? count : TOPranking;
    
    file = fopen("ranking.txt", "w");
    if(file != NULL) {
        for (int k = 0; k < saveCount; k++) {
            fprintf(file, "%s %d\n", entry[k].name, entry[k].score);
        }
        fclose(file);
    }

    drawRanking(h, cfg, a, actualScore, saveCount, entry);
}



#endif
