#ifndef APARTMENT_H
#define APARTMENT_H

#define MAX_STR 64
#define PHONE_LEN 20
#define ZIP_LEN 12

/* Is the apartment free or not? */
typedef enum {
    AVAILABLE,
    RENTED,
    RESERVED
} Status;

/* How much furniture does it have? */
typedef enum {
    FURNISHED,
    PARTIALLY_FURNISHED,
    UNFURNISHED
} Furnishing;

/* Nested struct 1: where the apartment is */
typedef struct {
    char street[MAX_STR];
    char city[MAX_STR];
    char district[MAX_STR];
    char zip[ZIP_LEN];
} Address;

/* Nested struct 2: who owns it */
typedef struct {
    char name[MAX_STR];
    char phone[PHONE_LEN];
} Owner;

/* The main item of the project */
typedef struct {
    int id;
    Address address;
    int rooms;
    double area;
    double price;
    int floor;
    Furnishing furnishing;
    Status status;
    Owner owner;
} Apartment;

typedef struct {
    Apartment *items;
    int count;
    int capacity;
} ApartmentList;

int growListings(ApartmentList *list);
int findById(Apartment listings[], int count, int id);
void printApartment(Apartment *listing);
int createApartment(Apartment listings[], int count);

#endif
