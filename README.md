# EV Charging Station Slot Booking Using Arrays in C

## Features

- Book an available charging slot.
- Cancel an existing booking.
- Display all charging slots and their status.
- Search bookings using vehicle numbers.
- Prevent duplicate bookings.
- Display the daily booking summary and total charges.

## Compile and Run

Using GCC:

```bash
gcc ev_slot_booking.c -o ev_slot_booking
./ev_slot_booking
```

On Windows:

```bash
gcc ev_slot_booking.c -o ev_slot_booking.exe
ev_slot_booking.exe
```

## Data Structures and Complexity

**Data Structures Used:**

- `timeSlot[][]` – Stores charging slot timings.
- `booked[]` – Stores the booking status of each slot.
- `owner[][]` – Stores vehicle owner names.
- `vehicle[][]` – Stores vehicle numbers.

**Time Complexity:**

| Operation | Complexity |
|---|---|
| Book Slot | O(n) |
| Cancel Booking | O(1) |
| Display Slots | O(n) |
| Search Vehicle | O(n) |
| Count Bookings | O(n) |

**Space Complexity:** O(n), for storing slot details.

Here, `n` represents the number of charging slots.

## Demo

The program provides an interactive menu to book, cancel, display, and search EV charging slots. Run:

```bash
./ev_slot_booking
```

## Limitations

- Only six charging slots are available.
- Each slot has a fixed duration of one hour.
- Booking details are not permanently stored.
- The system supports only one day's bookings.
- It does not include online payment or a graphical interface.
