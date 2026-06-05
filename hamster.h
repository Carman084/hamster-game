#ifndef HAMSTER_H
#define HAMSTER_H

enum {
    DONATION_SPEED_STEP = 1,
    MIN_COUNT = 2,
    BOOST_SPEED_BONUS = 2,
    HAMSTER_SKIN_COUNT = 4,
    MAX_COUNT = 5,
    MAX_BASE_SPEED = 5,
    BOOST_TICKS = 8,
    STEP_ENERGY = 20,
    SLEEP_TICKS = 45,
    MAX_NAME_LENGTH = 50,
    MAX_ENERGY = 100
};

typedef enum {
    COUNT_LETTERS = 3,
    MAX_SKIN = 4,
    MAX_EASTER_SPEED = 10
} MAX;

typedef struct {
    char* name;
    int position;
    int baseSpeed;
    int currentSpeed;
    int energy;
    int boostTicks;
    int laneY;
    int place;
    int finishTime;
    int sleepTicks;
    int skin;
} Hamster;

Hamster* createHamster(const char *name, int laneY);
void destroyHamster(Hamster *hamster);

Hamster** createHamsterArray(int count);
void destroyHamsterArray(Hamster** hamsters, int count);

int setHamsterName(Hamster* hamster, const char *name);
void applyDonation(Hamster* hamster);
void applyBoost(Hamster* hamster);
void updateHamster(Hamster* hamster);
#endif // HAMSTER_H
