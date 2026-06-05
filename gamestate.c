#include "gamestate.h"
#include <stdlib.h>

Game* createGame(int hamsterCount, int finishPosition, int frameDelay) {
    Game* game = (Game*)malloc(sizeof(Game));
    if (game) {
        game->hamsters = createHamsterArray(hamsterCount);
        game->places = (Hamster**)calloc(hamsterCount, sizeof(Hamster*));
        game->events = createRaceEvents();
        game->eventMessage = createEventMessage();
        game->hamsterCount = hamsterCount;
        game->finishedCount = 0;
        game->finishPosition = finishPosition;
        game->frameDelay = frameDelay;
        game->raceTicks = 0;
        if (!game->hamsters || !game->places || !game->events || !game->eventMessage) {
            destroyGame(game);
            game = NULL;
        }
    }
    return game;
}

void destroyGame(Game* game) {
    if (game != NULL) {
      destroyHamsterArray(game->hamsters, game->hamsterCount);
      free(game->places);
      destroyRaceEvents(game->events);
      destroyEventMessage(game->eventMessage);
      free(game);
    }
}

int addFinishedHamster(Game* game, Hamster* hamster) {
    int status = 0;
    if (game && hamster && hamster->place == 0 && game->finishedCount < game->hamsterCount) {
            game->places[game->finishedCount] = hamster;
            hamster->place = game->finishedCount + 1;
            hamster->finishTime = game->raceTicks;
            game->finishedCount++;
            status = 1;
    }
    return status;
}

int isRaceFinished(Game* game) {
    return game&& game->finishedCount == game->hamsterCount;
}

Hamster* getFirstPlace(Game* game) {
    Hamster* hamster = NULL;
    if (game != NULL && game->finishedCount > 0)
        hamster = game->places[0];
    return hamster;
}