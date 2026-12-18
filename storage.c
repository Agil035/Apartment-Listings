#include <stdio.h>
#include "storage.h"
#include "input.h"

/* Each field occupies one line. Accept both Windows and Unix line endings. */
int readField(FILE *file, char text[], int size)
{
    int length = 0;
    int ch = fgetc(file);

    while (ch != EOF && ch != '\n' && ch != '\r') {
        if (length >= size - 1 || ch < ' ' || ch == 127) {
            return 0;
        }
        text[length++] = (char)ch;
        ch = fgetc(file);
    }
    if (ch == '\r' && fgetc(file) != '\n') {
        return 0;
    }
    text[length] = '\0';
    return length > 0 && text[0] != ' ' && text[length - 1] != ' ';
}

int readFileInteger(FILE *file, int minimum, int maximum, int *value)
{
    char line[32];
    return readField(file, line, sizeof(line)) &&
           parseInteger(line, minimum, maximum, value);
}

int readFileDecimal(FILE *file, double *value)
{
    char line[32];
    return readField(file, line, sizeof(line)) &&
           parsePositiveDecimal(line, value);
}

/* The field order and the numbered choices match the creation menu. */
int readApartment(FILE *file, Apartment *item)
{
    int furnishing, status;

    if (!readFileInteger(file, 1, MAX_NUMBER, &item->id) ||
        !readField(file, item->address.street, MAX_STR) ||
        !readField(file, item->address.city, MAX_STR) ||
        !readField(file, item->address.district, MAX_STR) ||
        !readField(file, item->address.zip, ZIP_LEN)) {
        return 0;
    }

    if (!readFileInteger(file, 1, MAX_NUMBER, &item->rooms) ||
        !readFileDecimal(file, &item->area) ||
        !readFileDecimal(file, &item->price) ||
        !readFileInteger(file, -MAX_NUMBER, MAX_NUMBER, &item->floor) ||
        !readFileInteger(file, 1, 3, &furnishing) ||
        !readFileInteger(file, 1, 3, &status)) {
        return 0;
    }
    item->furnishing = (Furnishing)(furnishing - 1);
    item->status = (Status)(status - 1);

    return readField(file, item->owner.name, MAX_STR) &&
           readField(file, item->owner.phone, PHONE_LEN) &&
           allDigits(item->owner.phone);
}

int readListings(FILE *file, ApartmentList *list)
{
    long length;
    int count;
    Apartment item;

    /* Check the final position against the file size to catch extra data. */
    if (fseek(file, 0, SEEK_END) != 0) {
        return 0;
    }
    length = ftell(file);
    if (length < 0 || fseek(file, 0, SEEK_SET) != 0) {
        return 0;
    }
    if (length == 0) {
        return 1;
    }
    if (!readFileInteger(file, 0, MAX_NUMBER, &count)) {
        return 0;
    }

    while (list->count < count) {
        if (!readApartment(file, &item) ||
            findById(list->items, list->count, item.id) != -1) {
            return 0;
        }
        if (list->count == list->capacity && !growListings(list)) {
            return 0;
        }
        list->items[list->count] = item;
        list->count++;
    }
    return ftell(file) == length;
}

int loadListings(ApartmentList *list)
{
    int success;
    FILE *file = fopen("apartments.txt", "rb");
    if (file == NULL) {
        /* Create a missing file without truncating an existing one. */
        file = fopen("apartments.txt", "a+b");
    }
    if (file == NULL) {
        return 0;
    }

    success = readListings(file, list);
    if (fclose(file) != 0) {
        return 0;
    }
    return success;
}
