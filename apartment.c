#include <stdio.h>
#include "apartment.h"
#include "input.h"

int idInUse(Apartment listings[], int count, int id)
{
    int i;
    for (i = 0; i < count; i++) {
        if (listings[i].id == id) {
            return 1;
        }
    }
    return 0;
}

int readAddress(Address *address)
{
    printf("\nAddress\n");
    return readText("Street: ", address->street, MAX_STR) &&
           readText("City: ", address->city, MAX_STR) &&
           readText("District: ", address->district, MAX_STR) &&
           readText("ZIP code: ", address->zip, ZIP_LEN);
}

int readDetails(Apartment *listing)
{
    int choice;
    printf("\nApartment details\n");
    if (!readInteger("Rooms: ", 1, MAX_NUMBER, &listing->rooms) ||
        !readPositiveDecimal("Area (m2): ", &listing->area) ||
        !readPositiveDecimal("Price: ", &listing->price) ||
        !readInteger("Floor: ", -MAX_NUMBER, MAX_NUMBER, &listing->floor)) {
        return 0;
    }

    printf("1. Furnished   2. Partially furnished   3. Unfurnished\n");
    if (!readInteger("Furnishing: ", 1, 3, &choice)) {
        return 0;
    }
    /* The menu starts at 1 and both enumerations start at 0. */
    listing->furnishing = (Furnishing)(choice - 1);

    printf("1. Available   2. Rented   3. Reserved\n");
    if (!readInteger("Status: ", 1, 3, &choice)) {
        return 0;
    }
    listing->status = (Status)(choice - 1);
    return 1;
}

int readNewId(Apartment listings[], int count, int *id)
{
    while (readInteger("Listing ID: ", 1, MAX_NUMBER, id)) {
        if (!idInUse(listings, count, *id)) {
            return 1;
        }
        printf("That ID is already in use. Choose another ID.\n");
    }
    return 0;
}

int createApartment(Apartment listings[], int count)
{
    Apartment listing;
    printf("\nNew listing\n");
    if (!readNewId(listings, count, &listing.id) ||
        !readAddress(&listing.address) || !readDetails(&listing)) {
        return 0;
    }

    printf("\nOwner details\n");
    if (!readText("Name: ", listing.owner.name, MAX_STR) ||
        !readDigits("Phone (digits only): ", listing.owner.phone, PHONE_LEN)) {
        return 0;
    }

    /* Only a completed listing belongs in the array. */
    listings[count] = listing;
    printf("Added apartment %d: %d rooms, %.2f m2, floor %d, price %.2f\n",
           listing.id, listing.rooms, listing.area, listing.floor, listing.price);
    return 1;
}
