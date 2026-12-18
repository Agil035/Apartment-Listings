#ifndef INPUT_H
#define INPUT_H

#define MAX_NUMBER 999999999

/* The menu and the file reader use the same validation rules. */
int allDigits(char text[]);
int parseInteger(char line[], int minimum, int maximum, int *value);
int parsePositiveDecimal(char line[], double *value);

/* Each reader retries invalid input and returns 0 if input ends. */
int readText(char prompt[], char value[], int size);
int readDigits(char prompt[], char value[], int size);
int readInteger(char prompt[], int minimum, int maximum, int *value);
int readPositiveDecimal(char prompt[], double *value);

#endif
