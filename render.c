#include "render.h"
#include <ncursesw/curses.h>
#include <string.h>

int getLongestNameLength(Hamster** hamsters, int count) {
    int maxLength = 0;
    int currentLength = 0;
    for (int i = 0; i < count; i++) {
        currentLength = (int)strlen(hamsters[i]->name);
        if (currentLength > maxLength)
            maxLength = currentLength;
    }
    return maxLength;
}

int calculateHamsterX(Hamster* hamster, int startX, int finishX, int finishPosition) {
    int raceWidth = finishX - startX;
    int maxX = finishX - HAMSTER_WIDTH;
    int x = startX;
    if (finishPosition > 0)
        x = startX + hamster->position * raceWidth / finishPosition;
    if (maxX < startX)
        maxX = startX;
    if (x > maxX)
        x = maxX;
    if (x < startX)
        x = startX;
    return x;
}

void drawTrack(int y, int startX, int finishX) {
    mvaddch(y, startX, '|');
    for (int x = startX + 1; x < finishX; x++)
        mvaddch(y, x, '-');
    mvaddch(y, finishX, '|');
}

void drawHamster(Hamster* hamster, int y, int x) {
    if (hamster) {
        int skin = hamster->skin;
        switch (skin) {
        case FIRST_SKIN:
            mvprintw(y - 1, x, " (\\_/) ");
            mvprintw(y,     x, " ( o.o)");
            break;
        case SECOND_SKIN:
            mvprintw(y - 1, x, " /\\_/\\ ");
            mvprintw(y,     x, " ( o_o)");
            break;
        case THIRD_SKIN:
            mvprintw(y - 1, x, " (\\__/) ");
            mvprintw(y,     x, " (*-*)/");
            break;
        case FOURTH_SKIN:
            mvprintw(y - 1, x, " /)_/) ");
            mvprintw(y,     x, " ( -.-)");
            break;
        case MAX_SKIN:
            mvprintw(y - 1, x, " (\\_/) ");
            mvprintw(y,     x, " ( MAX)");
            break;
        }
    }
}

void drawParkingSign(int y, int x) {
    mvprintw(y - 1, x, "[P]");
    mvprintw(y, x, " | ");
}

void drawRace(Game* game) {
    int height = 0, width = 0, nameX = LEFT_PADDING;
    if (game) {
        erase();
        getmaxyx(stdscr, height, width);
        int startX = nameX + getLongestNameLength(game->hamsters, game->hamsterCount) + NAME_GAP;
        int finishX = width - LEFT_PADDING - DONATE_BUTTON_WIDTH - DONATE_GAP - 1;
        int neededHeight = TOP_MARGIN + game->hamsterCount * LANE_HEIGHT + 2;
        if (finishX - startX < FINISH_MIN_WIDTH || height < neededHeight)
            mvprintw(height / 2, LEFT_PADDING, "Terminal is too small.");
        else {
            mvprintw(1, LEFT_PADDING, "Hamster race | 1-5: energy boost | QWERT: give donut (+base speed)");
            if (strlen(game->eventMessage->text) > 0)
                mvprintw(2, LEFT_PADDING, "Event: %s", game->eventMessage->text);
            else
                mvprintw(2, LEFT_PADDING, "Event: waiting for chaos...");
            for (int i = 0; i < game->hamsterCount; i++) {
                int y = TOP_MARGIN + i * LANE_HEIGHT;
                mvprintw(y, nameX, "%s", game->hamsters[i]->name);
                drawTrack(y, startX, finishX);
                if (game->hamsters[i]->skin != MAX_SKIN)
                    mvprintw(y, width - LEFT_PADDING - DONATE_BUTTON_WIDTH - 1, "[DONUT %c]", "QWERT"[i]);
                else
                    drawParkingSign(y, width - LEFT_PADDING - DONATE_BUTTON_WIDTH - 1);
                int hamsterX = calculateHamsterX(game->hamsters[i], startX, finishX, game->finishPosition);
                drawHamster(game->hamsters[i], y, hamsterX);
                mvprintw(y + 1, nameX, "Energy: %3d Speed: %d Place: %d", game->hamsters[i]->energy, game->hamsters[i]->baseSpeed, game->hamsters[i]->place);
            }
            mvprintw(height - 2, LEFT_PADDING, "Race is running...");
        }
        refresh();
    }
}

