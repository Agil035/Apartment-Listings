# Apartment Listings

A command-line apartment listings project in C for Programming Principles I.

Create apartment listings and check how many you have entered. The current version holds up to 100 listings in memory. Exiting clears the session.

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
0. Exit
```

Choose `1` to enter a unique positive ID, the address, apartment details and owner information. The program asks again if a value is invalid. Only completed listings count. Choose `2` to check the total or `0` to exit.

- Use up to nine digits for whole numbers. Floors may be negative. Room counts must be positive.
- Enter positive area and price values with up to nine digits before the decimal point and up to two after it.
- Enter phone numbers using digits only. Phone numbers and ZIP codes keep leading zeros.
- Names and address fields accept spaces. The limit is 63 bytes per field, except for ZIP codes (11 bytes) and phone numbers (19 digits).

## Data model

[`main.c`](main.c) runs the menu. [`apartment.h`](apartment.h) defines the nine properties below. [`apartment.c`](apartment.c) checks IDs and creates listings using the input functions in [`input.h`](input.h) and [`input.c`](input.c).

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
