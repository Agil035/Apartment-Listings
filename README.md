# Apartment Listings

A command-line apartment listings project in C for Programming Principles I.

Create apartment listings, check the total and find a listing by its unique ID.

**Listings are saved automatically** in `apartments.txt` after each successful creation. The program loads them the next time you start it from the same folder.

## Build and run

Open `Apartment-Listings.cbp` in Code::Blocks and choose **Build and run** (F9). Alternatively, open PowerShell in the repository folder with GCC on your PATH and run the following commands.

```powershell
gcc -std=c11 -Wall -Wextra -pedantic main.c apartment.c input.c storage.c -o Apartment-Listings.exe
.\Apartment-Listings.exe
```

## Using the menu

```text
Apartment Listings
1. Create a listing
2. Show listing count
3. Find a listing by ID
0. Exit
```

- **Create a listing (`1`)** — Enter a unique positive ID, the address, apartment details and owner information. The program prompts you again for invalid values or duplicate IDs and confirms the addition after saving.
- **Show listing count (`2`)** — Check the total, including listings from previous sessions.
- **Find a listing by ID (`3`)** — Enter an ID to display all 13 fields, including the address and owner details. The program tells you if the list is empty or the ID is missing.
- **Exit (`0`)** — End the session and release the memory used by the listings.

To check that a listing was saved, create one with an unused ID, exit and run the program again from the same folder. Choose `3` and enter that ID to see the saved details.

## Input rules

- Use up to nine digits for whole numbers. Floors may be negative. Room counts must be positive.
- Enter positive area and price values with up to nine digits before the decimal point and up to two after it.
- Enter phone numbers using digits only. Phone numbers and ZIP codes keep leading zeros.
- Names and address fields accept spaces. The limit is 63 bytes per field, except for ZIP codes (11 bytes) and phone numbers (19 digits).

## Data model

[`apartment.h`](apartment.h) defines the nine properties of each `Apartment`. The address and owner are nested structures.

| Property | Values |
| --- | --- |
| ID | Listing identifier |
| Address | Street, city, district and ZIP code |
| Rooms | Room count |
| Area | Square metres |
| Price | Listing price |
| Floor | Floor number |
| Furnishing | Furnished, partially furnished or unfurnished |
| Status | Available, rented or reserved |
| Owner | Name and phone number |

## How listings are stored

[`storage.c`](storage.c) reads and writes files in the program's working directory. Use one running copy of the program per folder. Both data files are excluded from Git.

- `apartments.txt` is created on the first run. The first line of a saved file gives the listing count. Each listing uses 13 lines in the same order as the entry prompts. Furnishing and status use the menu numbers 1 to 3.
- `apartments.bak` holds the previous listings before the program rewrites a nonempty collection. If the backup fails, the program leaves the data file unchanged.

If a save fails, the new listing is not counted. The program tries to restore the previous records if writing the data file fails. Check permissions and disk space before trying again.

If the data file is unreadable or contains invalid or duplicate records, the program stops before opening the menu. To recover from a damaged file, close the program, keep a copy of the damaged file and copy a known good `apartments.bak` to `apartments.txt`. The backup may be one listing behind.

## Program structure

[`main.c`](main.c) runs the menu and tracks the array, listing count and capacity in an `ApartmentList`. The first allocation holds 10 listings. When the array fills up, [`apartment.c`](apartment.c) allocates a larger array, copies the existing listings and frees the old array. If allocation fails, the existing listings remain available.

The program uses the same linear search to check for duplicate IDs and retrieve a listing. [`input.h`](input.h) and [`input.c`](input.c) provide the input validation functions.
