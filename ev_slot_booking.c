#include <stdio.h>
#include <string.h>

#define SLOTS 6
#define NAME_LEN 30
#define VEH_LEN 15
#define RATE 120

char timeSlot[SLOTS][20] = {
    "09:00 - 10:00", "10:00 - 11:00", "11:00 - 12:00",
    "12:00 - 13:00", "13:00 - 14:00", "14:00 - 15:00"
};

int booked[SLOTS];
char owner[SLOTS][NAME_LEN];
char vehicle[SLOTS][VEH_LEN];
int totalBooked = 0;
int totalCancelled = 0;

void clearInput(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* Clear invalid input */
    }
}

int countBooked(void) {
    int i, count = 0;
    for (i = 0; i < SLOTS; i++) {
        if (booked[i] == 1) {
            count++;
        }
    }
    return count;
}

void bookSlot(void) {
    int s;

    if (countBooked() == SLOTS) {
        printf("\nSorry, all %d slots are booked for today.\n", SLOTS);
        return;
    }

    printf("Enter slot number (1-%d): ", SLOTS);
    if (scanf("%d", &s) != 1) {
        clearInput();
        printf("\nInvalid slot number. Booking not done.\n");
        return;
    }

    if (s < 1 || s > SLOTS) {
        printf("\nInvalid slot number. Booking not done.\n");
        return;
    }

    s--;

    if (booked[s] == 1) {
        printf("\nSorry, slot %d is already booked.\n", s + 1);
        return;
    }

    printf("Enter owner name: ");
    if (scanf(" %29[^\n]", owner[s]) != 1) {
        clearInput();
        printf("\nInvalid owner name. Booking not done.\n");
        return;
    }

    printf("Enter vehicle number: ");
    if (scanf(" %14s", vehicle[s]) != 1) {
        clearInput();
        printf("\nInvalid vehicle number. Booking not done.\n");
        return;
    }

    booked[s] = 1;
    totalBooked++;

    printf("\nSlot booked successfully!\n");
    printf("Slot number : %d\n", s + 1);
    printf("Time        : %s\n", timeSlot[s]);
    printf("Owner       : %s\n", owner[s]);
    printf("Vehicle     : %s\n", vehicle[s]);
    printf("Charges     : Rs. %d\n", RATE);
}

void cancelSlot(void) {
    int s;

    printf("Enter slot number to cancel (1-%d): ", SLOTS);
    if (scanf("%d", &s) != 1) {
        clearInput();
        printf("\nInvalid slot number.\n");
        return;
    }

    if (s < 1 || s > SLOTS) {
        printf("\nInvalid slot number.\n");
        return;
    }

    s--;

    if (booked[s] == 0) {
        printf("\nSlot %d is not booked.\n", s + 1);
        return;
    }

    booked[s] = 0;
    totalCancelled++;
    printf("\nBooking of slot %d (%s) is cancelled.\n", s + 1, vehicle[s]);
    owner[s][0] = '\0';
    vehicle[s][0] = '\0';
}

void displaySlots(void) {
    int i;

    printf("\n%-5s %-15s %-10s %-15s %-12s\n",
           "Slot", "Time", "Status", "Owner", "Vehicle");
    printf("---------------------------------------------------------------\n");

    for (i = 0; i < SLOTS; i++) {
        if (booked[i] == 1) {
            printf("%-5d %-15s %-10s %-15s %-12s\n",
                   i + 1, timeSlot[i], "Booked", owner[i], vehicle[i]);
        } else {
            printf("%-5d %-15s %-10s %-15s %-12s\n",
                   i + 1, timeSlot[i], "Free", "-", "-");
        }
    }

    printf("Free slots: %d of %d\n", SLOTS - countBooked(), SLOTS);
}

void searchVehicle(void) {
    char num[VEH_LEN];
    int i, found = 0;

    printf("Enter vehicle number: ");
    if (scanf(" %14s", num) != 1) {
        clearInput();
        printf("\nInvalid vehicle number.\n");
        return;
    }

    for (i = 0; i < SLOTS; i++) {
        if (booked[i] == 1 && strcmp(vehicle[i], num) == 0) {
            printf("\nBooking found: Slot %d, %s, Owner: %s\n",
                   i + 1, timeSlot[i], owner[i]);
            found = 1;
        }
    }

    if (found == 0) {
        printf("\nNo booking found for vehicle %s.\n", num);
    }
}

int main(void) {
    int choice;

    printf("==========================================\n");
    printf("     EV CHARGING STATION SLOT BOOKING\n");
    printf("==========================================\n");

    while (1) {
        printf("\n1. Book Slot\n");
        printf("2. Cancel Booking\n");
        printf("3. Display All Slots\n");
        printf("4. Search by Vehicle Number\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            if (feof(stdin)) {
                break;
            }
            clearInput();
            printf("\nInvalid choice. Please enter 1 to 5.\n");
            continue;
        }

        if (choice == 1) {
            bookSlot();
        } else if (choice == 2) {
            cancelSlot();
        } else if (choice == 3) {
            displaySlots();
        } else if (choice == 4) {
            searchVehicle();
        } else if (choice == 5) {
            break;
        } else {
            printf("\nInvalid choice. Please enter 1 to 5.\n");
        }
    }

    printf("\n--- DAY SUMMARY ---\n");
    printf("Bookings made       : %d\n", totalBooked);
    printf("Bookings cancelled  : %d\n", totalCancelled);
    printf("Slots booked now    : %d\n", countBooked());
    printf("Amount to collect   : Rs. %d\n", countBooked() * RATE);
    printf("\nThank you for using the EV Charging Station Slot Booking!\n");

    return 0;
}
