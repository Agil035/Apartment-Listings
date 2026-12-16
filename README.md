# Apartment Listings

A command-line apartment listings project in C for Programming Principles I.

The current program creates one sample apartment in memory, prints a summary and exits. It takes no input and saves no data. Interactive listing management, search, filtering, sorting and file storage are planned.

## Build and run

Open `Apartment-Listings.cbp` in Code::Blocks and choose **Build and run** (F9). Alternatively, open PowerShell in the repository folder with GCC on your PATH and run the following commands.

```powershell
gcc -std=c11 -Wall -Wextra -pedantic main.c -o Apartment-Listings.exe
.\Apartment-Listings.exe
```

The sample should print one line.

```text
Apartment 1: 3 rooms, 85.5 m2, floor 5, price 450.00
```

## Data model

[`apartment.h`](apartment.h) defines the nine properties of an apartment. [`main.c`](main.c) sets the sample's ID, rooms, area, price, floor, furnishing and status. The two nested records are unused in this example.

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
