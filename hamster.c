#include "hamster.h"
#include <string.h>
#include "stdlib.h"
#include "stdio.h"
#include <ctype.h>

char* copyString(const char *source) {
    size_t length = strlen(source) + 1;
    char* copy = malloc(length);
    if (copy)
        memcpy(copy, source, length);
    return copy;
}

Hamster* createHamster(const char* name, int laneY) {
    Hamster* hamster = NULL;
    if (name) {
        hamster = malloc(sizeof(Hamster));
        if (hamster) {
            hamster->name = NULL;
            hamster->position = 0;
            hamster->baseSpeed = 1;
            hamster->sleepTicks = 0;
            hamster->currentSpeed = 1;
            hamster->energy = MAX_ENERGY;
            hamster->boostTicks = 0;
            hamster->laneY = laneY;
            hamster->place = 0;
            hamster->finishTime = 0;
            hamster->skin = rand() % HAMSTER_SKIN_COUNT;
            if (!setHamsterName(hamster, name)) {
                destroyHamster(hamster);
                hamster = NULL;
            }
        }
    }
    return hamster;
}

Hamster** createHamsterArray(int count) {
    Hamster** hamsters = NULL;
    int created = 1;
    if (count >= MIN_COUNT && count <= MAX_COUNT) {
        hamsters = calloc(count, sizeof(Hamster*));
        created = hamsters ? 1 : 0;
        for (int i = 0; i < count && created; i++) {
            char defaultName[MAX_NAME_LENGTH];
            snprintf(defaultName, sizeof(defaultName), "Hamster %d", i + 1);
            hamsters[i] = createHamster(defaultName, 4 + i * 4);
            created = hamsters[i] ? 1 : 0;
        }
        if (!created) {
            destroyHamsterArray(hamsters, count);
            hamsters = NULL;
        }
    }
    return hamsters;
}

void destroyHamster(Hamster* hamster) {
    if (hamster != NULL) {
        free(hamster->name);
        free(hamster);
    }
}

void destroyHamsterArray(Hamster** hamsters, int count) {
    if (hamsters != NULL) {
        for (int i = 0; i < count; i++)
            destroyHamster(hamsters[i]);
        free(hamsters);
    }
}

void applyBoost(Hamster* hamster) {
    if (hamster) {
        if (hamster->energy >= STEP_ENERGY) {
            hamster->energy -= STEP_ENERGY;
            hamster->boostTicks = BOOST_TICKS;
        }
    }
}

void applyDonation(Hamster* hamster) {
    if (hamster) {
        if (hamster->baseSpeed < MAX_BASE_SPEED) {
            hamster->baseSpeed += DONATION_SPEED_STEP;
            hamster->boostTicks = BOOST_TICKS;
        }
    }
}

void updateHamster(Hamster* hamster) {
    if (hamster) {
        if (hamster->sleepTicks > 0) {
            hamster->currentSpeed = 0;
            hamster->sleepTicks--;
        }
        else {
            hamster->currentSpeed = hamster->baseSpeed;
            if (hamster->boostTicks > 0) {
                hamster->currentSpeed += BOOST_SPEED_BONUS;
                hamster->boostTicks--;
            }
            hamster->position += hamster->currentSpeed;
            if (hamster->energy < MAX_ENERGY)
                hamster->energy++;
        }
    }
}

int isMaxName(const char* name) {
    return name && (strlen(name) == COUNT_LETTERS) && (!strcasecmp(name, "max"));
}

void applyMax(Hamster* hamster) {
    if (hamster) {
        hamster->baseSpeed = MAX_EASTER_SPEED;
        hamster->currentSpeed = MAX_EASTER_SPEED;
        hamster->energy = MAX_ENERGY;
        hamster->skin = MAX_SKIN;
    }
}

int setHamsterName(Hamster* hamster, const char* name) {
    int status = 0;
    char* newName = NULL;
    if (hamster && name) {
        newName = copyString(name);
        if (newName != NULL) {
            free(hamster->name);
            hamster->name = newName;
            status = 1;
            if (isMaxName(name))
                applyMax(hamster);
        }
    }
    return status;
}