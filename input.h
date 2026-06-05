#ifndef INPUT_H
#define INPUT_H

#include "hamster.h"
#include "inputhandler.h"

enum {
    BUFF = 32,
    COUNT_INPUT_WIDTH = 30
};

typedef enum {
    FIRST,
    SECOND,
    THIRD,
    FOURTH,
    FIFTH
} Hamsters;

int askHamsterCount();
void askHamsterNames(Hamster** hamsters, int count);
void handleRaceInput(Hamster** hamsters, int count, int key);

#endif // INPUT_H
