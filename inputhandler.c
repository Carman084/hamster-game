#include "inputhandler.h"

#include <ncursesw/curses.h>
#include <string.h>

int checkEnterKey(int key) {
    return key == '\n' || key == '\r';
}

int checkBackspaceKey(int key) {
    return key == KEY_BACKSPACE || key == ASCII_DELETE || key == ASCII_BACKSPACE;
}

int checkTextKey(int key) {
    return key >= FIRST_PRINTABLE_ASCII && key <= LAST_PRINTABLE_ASCII;
}

void clearField(int row, int col, int width) {
    for (int i = 0; i < width; i++)
        mvaddch(row, col + i, ' ');
}

void drawTextField(TextField* field, int length) {
    if (field) {
        int inputCol = field->col + (int)strlen(field->prompt);
        mvprintw(field->row, field->col, "%s", field->prompt);
        clearField(field->row, inputCol, field->fieldWidth);
        mvprintw(field->row, inputCol, "%s", field->buffer);
        move(field->row, inputCol + length);
        refresh();
    }
}

int readTextField(TextField* field) {
    int length = 0;
    int isFinished = 0;
    if (field && field->buffer && field->prompt && field->bufferSize > 0 && field->fieldWidth > 0) {
        int limit = field->fieldWidth;
        if (limit > field->bufferSize - 1)
            limit = field->bufferSize - 1;
        field->buffer[0] = '\0';
        noecho();
        curs_set(1);
        drawTextField(field, length);
        while (!isFinished) {
            int key = getch();
            if (checkEnterKey(key))
                isFinished = 1;
            else if (checkBackspaceKey(key) && length > 0) {
                length--;
                field->buffer[length] = '\0';
            }
            else if (checkTextKey(key) && length < limit) {
                field->buffer[length++] = (char)key;
                field->buffer[length] = '\0';
            }
            drawTextField(field, length);
        }
        curs_set(0);
    }
    return length;
}