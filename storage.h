#ifndef STORAGE_H
#define STORAGE_H

#include "apartment.h"

/* Load into an empty list at startup. On failure, discard the list. */
int loadListings(ApartmentList *list);

/* Save the completed entry before increasing the list's count. */
int saveNewListing(ApartmentList *list);

#endif
