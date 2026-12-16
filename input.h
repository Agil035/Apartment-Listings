#ifndef INPUT_H
#define INPUT_H

#define MAX_NUMBER 999999999

/* Each reader retries invalid input and returns 0 if input ends. */
int readText(char prompt[], char value[], int size);
int readDigits(char prompt[], char value[], int size);
int readInteger(char prompt[], int minimum, int maximum, int *value);
int readPositiveDecimal(char prompt[], double *value);

#endif
