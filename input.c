#include "input.h"
#include <stdlib.h>
#include <ncursesw/curses.h>
#include "string.h"
#include <ctype.h>

int readCenteredText(const char* prompt, char* buffer, int bufferSize, int fieldWidth) {
    TextField field;
    int height = 0, width = 0;
    clear();
    getmaxyx(stdscr, height, width);
    field.row = height / 2 - 1;
    field.col = (width - (int)strlen(prompt) - fieldWidth) / 2;
    field.fieldWidth = fieldWidth;
    field.prompt = prompt;
    field.buffer = buffer;
    field.bufferSize = bufferSize;
    return readTextField(&field);
}

int askHamsterCount() {
    char input[BUFF];
    char* end = NULL;
    int count = 0,isCorrect = 0, height = 0, width = 0;
    while (!isCorrect) {
        clear();
        getmaxyx(stdscr, height, width);
        int row = height / 2 - 1, col = (width - COUNT_INPUT_WIDTH) / 2;
        char prompt[BUFF];
        snprintf(prompt, sizeof(prompt), "Enter hamster count (%d-%d): ", MIN_COUNT, MAX_COUNT);
        readCenteredText(prompt, input, sizeof(input), COUNT_INPUT_WIDTH);
        long value = strtol(input, &end, 10);
        if (end != input && *end == '\0' && value >= MIN_COUNT && value <= MAX_COUNT) {
            count = (int)value;
            isCorrect = 1;
        }
        else {
            mvprintw(row + 2, col, "Wrong count. Press any key and try again.");
            refresh();
            getch();
        }
    }
    return count;
}

void askHamsterNames(Hamster** hamsters, int count) {
    char name[MAX_NAME_LENGTH];
    int height = 0, width = 0;
    for (int i = 0; i < count; i++) {
        clear();
        getmaxyx(stdscr, height, width);
        int row = height / 2 - 1, col = (width - COUNT_INPUT_WIDTH) / 2;
        char prompt[BUFF];
        snprintf(prompt, sizeof(prompt), "Enter name for hamster %d: ", i + 1);
        memset(name, 0, sizeof(name));
        readCenteredText(prompt, name, sizeof(name), COUNT_INPUT_WIDTH);
        if (strlen(name) > 0) {
            if (!setHamsterName(hamsters[i], name)) {
                mvprintw(row + 2, col, "Name error. Default name will be used.");
                refresh();
                getch();
            }
        }
    }
}

int getBoostIndexByKey(int key) {
    int index = -1;
    if (key >= '1' && key <= '5')
        index = key - '1';
    return index;
}

int getDonationIndexByKey(int key) {
    int index = -1;
    if (tolower(key) == 'q')
        index = FIRST;
    else if (tolower(key) == 'w')
        index = SECOND;
    else if (tolower(key) == 'e')
        index = THIRD;
    else if (tolower(key) == 'r')
        index = FOURTH;
    else if (tolower(key) == 't')
        index = FIFTH;
    return index;
}

void handleRaceInput(Hamster** hamsters, int count, int key) {
    int index = getBoostIndexByKey(key);
    if (index >= 0 && index < count)
        applyBoost(hamsters[index]);
    index = getDonationIndexByKey(key);
    if (index >= 0 && index < count)
        applyDonation(hamsters[index]);
}