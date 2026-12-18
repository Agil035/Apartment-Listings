#ifndef STORAGE_H
#define STORAGE_H

#include "apartment.h"

/* Load into an empty list at startup. On failure, discard the list. */
int loadListings(ApartmentList *list);

#endif
