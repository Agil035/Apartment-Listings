#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "input.h"

int readText(char prompt[], char value[], int size)
{
    int ch, length, invalid;

    while (1) {
        printf("%s", prompt);
        length = 0;
        invalid = 0;
        ch = fgetc(stdin);

        /* Consume the whole line even when the field is already full. */
        while (ch != '\n' && ch != EOF) {
            if (ch < ' ' || ch == 127 || length >= size - 1) {
                invalid = 1;
            } else if (ch != ' ' || length > 0) {
                value[length++] = (char)ch;
            }
            ch = fgetc(stdin);
        }

        if (ch == EOF && length == 0) {
            return 0;
        }
        while (length > 0 && value[length - 1] == ' ') {
            length--;
        }
        value[length] = '\0';

        if (!invalid && length > 0) {
            return 1;
        }
        printf("Enter nonblank text using at most %d bytes.\n", size - 1);
    }
}

int allDigits(char text[])
{
    int i;
    for (i = 0; text[i] != '\0'; i++) {
        if (text[i] < '0' || text[i] > '9') {
            return 0;
        }
    }
    return i > 0;
}

int readDigits(char prompt[], char value[], int size)
{
    while (readText(prompt, value, size)) {
        if (allDigits(value)) {
            return 1;
        }
        printf("Enter digits only.\n");
    }
    return 0;
}

int parseInteger(char line[], int minimum, int maximum, int *value)
{
    int start = 0;
    int number;

    if (line[0] == '-') {
        start = 1;
    }
    /* Nine digits fit in an int on the course compiler. */
    if (strlen(line + start) > 9 || !allDigits(line + start)) {
        return 0;
    }
    number = atoi(line);
    if (number < minimum || number > maximum) {
        return 0;
    }
    *value = number;
    return 1;
}

int readInteger(char prompt[], int minimum, int maximum, int *value)
{
    char line[32];

    while (readText(prompt, line, sizeof(line))) {
        if (parseInteger(line, minimum, maximum, value)) {
            return 1;
        }
        printf("Enter a whole number from %d to %d.\n", minimum, maximum);
    }
    return 0;
}

int validDecimal(char line[])
{
    int i = 0;
    while (line[i] >= '0' && line[i] <= '9') {
        i++;
    }
    if (i == 0 || i > 9) {
        return 0;
    }
    if (line[i] == '\0') {
        return 1;
    }
    if (line[i] != '.') {
        return 0;
    }
    return strlen(line + i + 1) <= 2 && allDigits(line + i + 1);
}

int parsePositiveDecimal(char line[], double *value)
{
    double number;
    if (!validDecimal(line)) {
        return 0;
    }
    number = atof(line);
    if (number <= 0) {
        return 0;
    }
    *value = number;
    return 1;
}

int readPositiveDecimal(char prompt[], double *value)
{
    char line[32];

    while (readText(prompt, line, sizeof(line))) {
        if (parsePositiveDecimal(line, value)) {
            return 1;
        }
        printf("Enter a positive number with up to 9 whole digits and 2 decimal places.\n");
    }
    return 0;
}
