#ifndef RENDER_H
#define RENDER_H

#include "gamestate.h"

typedef enum {
    LEFT_PADDING = 2,
    NAME_GAP = 2,
    DONATE_GAP = 2,
    TOP_MARGIN = 5,
    LANE_HEIGHT = 3,
    HAMSTER_WIDTH = 8,
    DONATE_BUTTON_WIDTH = 13,
    FINISH_MIN_WIDTH = 20
} ScreenParams;

typedef enum {
    FIRST_SKIN,
    SECOND_SKIN,
    THIRD_SKIN,
    FOURTH_SKIN,
} Skins;


void drawRace(Game* game);

#endif // RENDER_H
