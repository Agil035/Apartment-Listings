#include <stdio.h>
#include "storage.h"
#include "input.h"

#define DATA_FILE "apartments.txt"
#define BACKUP_FILE "apartments.bak"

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
    FILE *file = fopen(DATA_FILE, "rb");
    if (file == NULL) {
        /* Create a missing file without truncating an existing one. */
        file = fopen(DATA_FILE, "a+b");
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

/* Match readApartment's field order and its menu choices numbered 1 to 3. */
int writeApartment(FILE *file, Apartment *item)
{
    if (fprintf(file, "%d\n%s\n%s\n%s\n%s\n", item->id,
                item->address.street, item->address.city,
                item->address.district, item->address.zip) < 0) {
        return 0;
    }
    if (fprintf(file, "%d\n%.2f\n%.2f\n%d\n%d\n%d\n",
                item->rooms, item->area, item->price, item->floor,
                item->furnishing + 1, item->status + 1) < 0) {
        return 0;
    }
    return fprintf(file, "%s\n%s\n", item->owner.name, item->owner.phone) >= 0;
}

int writeAndClose(FILE *file, Apartment items[], int count)
{
    int i, success;

    success = fprintf(file, "%d\n", count) >= 0;
    for (i = 0; i < count && success; i++) {
        success = writeApartment(file, &items[i]);
    }
    /* Buffered writes can fail when the file is closed. */
    if (fclose(file) != 0) {
        return 0;
    }
    return success;
}

int saveNewListing(ApartmentList *list)
{
    FILE *file;

    /* The new listing is at items[count] until the save succeeds. */
    if (list->count > 0) {
        file = fopen(BACKUP_FILE, "w");
        if (file == NULL || !writeAndClose(file, list->items, list->count)) {
            printf("Cannot create apartments.bak. The data file was left unchanged.\n");
            return 0;
        }
    }

    file = fopen(DATA_FILE, "w");
    if (file == NULL) {
        printf("Cannot open apartments.txt for writing. Check file permissions.\n");
        return 0;
    }
    if (writeAndClose(file, list->items, list->count + 1)) {
        return 1;
    }

    /* A failed write can leave a partial file. Restore the old records. */
    printf("Cannot save apartments.txt. Check available disk space.\n");
    file = fopen(DATA_FILE, "w");
    if (file == NULL || !writeAndClose(file, list->items, list->count)) {
        printf("Could not restore apartments.txt.\n");
        if (list->count > 0) {
            printf("The previous listings are in apartments.bak.\n");
        }
    }
    return 0;
}
