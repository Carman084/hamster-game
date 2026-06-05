#ifndef INPUTHANDLER_H
#define INPUTHANDLER_H

enum {
    ASCII_BACKSPACE = 8,
    FIRST_PRINTABLE_ASCII = 32,
    LAST_PRINTABLE_ASCII = 126,
    ASCII_DELETE = 127
};

typedef struct {
    int row;
    int col;
    int fieldWidth;
    const char* prompt;
    char* buffer;
    int bufferSize;
} TextField;

int readTextField(TextField* field);

#endif // INPUTHANDLER_H
