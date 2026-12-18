#include <stdio.h>
#include <stdlib.h>
#include "apartment.h"
#include "input.h"
#include "storage.h"

void showMenu(void)
{
    printf("\nApartment Listings\n");
    printf("1. Create a listing\n");
    printf("2. Show listing count\n");
    printf("3. Find a listing by ID\n");
    printf("0. Exit\n");
}

void lookUpApartment(ApartmentList *list)
{
    int id, index;

    if (list->count == 0) {
        printf("There are no listings yet.\n");
        return;
    }
    if (!readInteger("Listing ID: ", 1, MAX_NUMBER, &id)) {
        return;
    }

    index = findById(list->items, list->count, id);
    if (index == -1) {
        printf("No listing found with ID %d.\n", id);
    } else {
        printApartment(&list->items[index]);
    }
}

void runMenu(ApartmentList *list)
{
    int choice;

    printf("New listings are kept only until you exit.\n");
    while (1) {
        showMenu();
        if (!readInteger("Choice: ", 0, 3, &choice) || choice == 0) {
            return;
        }

        if (choice == 2) {
            printf("Total listings: %d\n", list->count);
        } else if (choice == 3) {
            lookUpApartment(list);
        } else if (list->count == list->capacity && !growListings(list)) {
            printf("Cannot allocate space for another listing.\n");
        } else if (createApartment(list->items, list->count)) {
            list->count++;
        } else {
            printf("\nInput ended. The incomplete listing was discarded.\n");
            return;
        }
    }
}

int main(void)
{
    ApartmentList list;
    list.items = NULL;
    list.count = 0;
    list.capacity = 0;

    if (!loadListings(&list)) {
        printf("Could not load apartments.txt. Check file access and listing data.\n");
        free(list.items);
        return 1;
    }
    runMenu(&list);
    free(list.items);
    return 0;
}
