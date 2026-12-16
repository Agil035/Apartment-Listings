#include <stdio.h>
#include "apartment.h"
#include "input.h"

#define CAPACITY 100

void showMenu(void)
{
    printf("\nApartment Listings\n");
    printf("1. Create a listing\n");
    printf("2. Show listing count\n");
    printf("0. Exit\n");
}

int main(void)
{
    Apartment listings[CAPACITY];
    int count = 0;
    int choice;

    printf("Listings are kept only until you exit.\n");
    while (1) {
        showMenu();
        if (!readInteger("Choice: ", 0, 2, &choice) || choice == 0) {
            return 0;
        }

        if (choice == 2) {
            printf("Total listings: %d\n", count);
        } else if (count == CAPACITY) {
            printf("The maximum of %d listings has been reached.\n", CAPACITY);
        } else if (createApartment(listings, count)) {
            count++;
        } else {
            printf("\nInput ended. The incomplete listing was discarded.\n");
            return 0;
        }
    }
}
