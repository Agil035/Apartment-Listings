#include <stdio.h>
#include "apartment.h"

int main() {
    Apartment a;

    a.id = 1;
    a.rooms = 3;
    a.area = 85.5;
    a.price = 450.0;
    a.floor = 5;
    a.furnishing = FURNISHED;
    a.status = AVAILABLE;

    printf("Apartment %d: %d rooms, %.1f m2, floor %d, price %.2f\n",
           a.id, a.rooms, a.area, a.floor, a.price);

    return 0;
}
