#include "game.h"
#include "ctype.h"
#include "hamster.h"
#include "gamestate.h"
#include "input.h"
#include "render.h"
#include "event.h"
#include <ncursesw/curses.h>
#include <stdlib.h>
#include <time.h>

void initNcurses();
int checkExitKey(int key);
void waitExitKey();
void closeNcurses();
void runRace(Game* game);
void updateRace(Game* game);
void updateEventMessage(Game* game);
void showPlace(Game* game);

void runGame() {
    int hamsterCount = 0;
    srand((unsigned int)time(NULL));
    initNcurses();
    hamsterCount = askHamsterCount();
    Game* game = createGame(hamsterCount, FINISH_POSITION, FRAME_DELAY);
    if (game) {
        askHamsterNames(game->hamsters, game->hamsterCount);
        runRace(game);
        flushinp();
        showPlace(game);
        waitExitKey();
        destroyGame(game);
    }
    else {
        clear();
        mvprintw(2, 2, "Memory allocation error.");
        mvprintw(4, 2, "Press X to exit...");
        refresh();
        waitExitKey();
    }
    closeNcurses();
}

void runRace(Game* game) {
    nodelay(stdscr, TRUE);
    while (!isRaceFinished(game)) {
        int key = getch();
        if (key != ERR)
            handleRaceInput(game->hamsters, game->hamsterCount, key);
        updateEventMessage(game);
        updateRace(game);
        drawRace(game);
        game->raceTicks++;
        napms(game->frameDelay);
    }
    nodelay(stdscr, FALSE);
    flushinp();
}

void initNcurses() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
}

void closeNcurses() {
    curs_set(1);
    echo();
    nocbreak();
    keypad(stdscr, FALSE);
    endwin();
}

void updateRace(Game* game) {
    for (int i = 0; i < game->hamsterCount; i++) {
        if (!game->hamsters[i]->place) {
            updateHamster(game->hamsters[i]);
            if (game->hamsters[i]->position >= game->finishPosition)
                addFinishedHamster(game, game->hamsters[i]);
        }
    }
}

void updateEventMessage(Game* game) {
    if (tryRandomEvent(game->events, game->hamsters, game->hamsterCount, game->eventMessage))
        game->eventMessage->ticks = EVENT_MESSAGE_TICKS;
    if (game->eventMessage->ticks > 0)
        game->eventMessage->ticks--;
    else
        game->eventMessage->text[0] = '\0';
}

void showPlace(Game* game) {
    int height = 0, width = 0;
    int row = 0, col = 0;
    Hamster* winner = getFirstPlace(game);
    erase();
    getmaxyx(stdscr, height, width);
    row = height / 2 - game->hamsterCount / 2 - 2;
    col = width / 2 - 15;
    if (winner)
        mvprintw(row, col, "Winner: %s", winner->name);
    mvprintw(row + 2, col, "Final results:");

    for (int i = 0; i < game->finishedCount; i++){
        double seconds = game->places[i]->finishTime * game->frameDelay / FINISH_POSITION;
        mvprintw(row + 4 + i, col, "%d. %s - %.1f sec", i + 1, game->places[i]->name, seconds);
    }
    mvprintw(row + 6 + game->finishedCount, col, "Press X to exit...");
    refresh();
}

int checkExitKey(int key) {
    return tolower(key) == 'x';
}

void waitExitKey() {
    int key = 0;
    while (!checkExitKey(key))
        key = getch();
}