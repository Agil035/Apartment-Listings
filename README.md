# Apartment Listings

A command-line apartment listings project in C for Programming Principles I.

Create apartment listings, check the total and find a listing by its unique ID.

**Listings are stored in memory only.** The array grows automatically as you add listings. Exiting clears all records.

## Build and run

Open `Apartment-Listings.cbp` in Code::Blocks and choose **Build and run** (F9). Alternatively, open PowerShell in the repository folder with GCC on your PATH and run the following commands.

```powershell
gcc -std=c11 -Wall -Wextra -pedantic main.c apartment.c input.c -o Apartment-Listings.exe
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

- **Create a listing (`1`)** — Enter a unique positive ID, the address, apartment details and owner information. The program prompts you again for invalid values or duplicate IDs.
- **Show listing count (`2`)** — Check how many complete listings you have entered in this session.
- **Find a listing by ID (`3`)** — Enter an ID to display all 13 fields, including the address and owner details. The program tells you if the list is empty or the ID is missing.
- **Exit (`0`)** — End the session and release the memory used by the listings.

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

[`main.c`](main.c) runs the menu and tracks the array, listing count and capacity in an `ApartmentList`. The first allocation holds 10 listings. When the array fills up, [`apartment.c`](apartment.c) allocates a larger array, copies the existing listings and frees the old array. If allocation fails, the existing listings remain available.

The program uses the same linear search to check for duplicate IDs and retrieve a listing. [`input.h`](input.h) and [`input.c`](input.c) provide the input validation functions.
