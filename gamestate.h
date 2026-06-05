#ifndef GAMESTATE_H
#define GAMESTATE_H

#include "hamster.h"
#include "event.h"

typedef struct {
    Hamster** hamsters;
    int hamsterCount;
    Hamster** places;
    int finishedCount;
    int finishPosition;
    int frameDelay;
    int raceTicks;
    RaceEvents* events;
    EventMessage* eventMessage;
} Game;

Game* createGame(int hamsterCount, int finishPosition, int frameDelay);
void destroyGame(Game* game);
int addFinishedHamster(Game* game, Hamster* hamster);
int isRaceFinished(Game* game);
Hamster* getFirstPlace(Game* game);

#endif // GAMESTATE_H
