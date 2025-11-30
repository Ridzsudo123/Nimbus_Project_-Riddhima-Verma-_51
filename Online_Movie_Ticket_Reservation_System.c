#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//--------------------------------------------------
// STRUCTURE FOR BOOKING
//--------------------------------------------------

struct Booking {
    char name[50];
    char phone[15];
    int seat;
    int id;
};

//--------------------------------------------------
// GLOBAL VARIABLES
//--------------------------------------------------

struct Booking normalBookings[300];
struct Booking advanceBookings[300];

int normalCount = 0;
int advanceCount = 0;

int bookingID = 2000;

//--------------------------------------------------
// MOVIE LISTS
//--------------------------------------------------

char *normalMovies[] = {
    "Moon Knight",
    "ASUR",
    "Interstellar"
};

char *advanceMovies[] = {
    "Breaking Bad",
    "Kantara"
};

//--------------------------------------------------
// SEAT ARRAYS
//--------------------------------------------------

int normalSeats[3][101] = {0};
int advanceSeats[2][101] = {0};

//--------------------------------------------------
// FUNCTION DECLARATIONS
//--------------------------------------------------

void mainMenu();
void normalBooking();
void advanceBooking();
void showSeats(int *arr);
void reserveSeat(int *arr, int type, int movieChoice);
int payment();
void printTicket(struct Booking b, int movieChoice, int type);

//--------------------------------------------------
// MAIN FUNCTION
//--------------------------------------------------

int main() {
    mainMenu();
    return 0;
}

//--------------------------------------------------
// MAIN MENU
//--------------------------------------------------

void mainMenu() {
    int choice;

    while (1) {
        printf("\n============= MOVIE BOOKING SYSTEM =============\n");
        printf("1. Normal Booking (Current Movies)\n");
        printf("2. Advance Booking (Upcoming Movies)\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: normalBooking(); break;
            case 2: advanceBooking(); break;
            case 3: exit(0);
            default: printf("Invalid choice! Try again.\n");
        }
    }
}

//--------------------------------------------------
// NORMAL BOOKING
//--------------------------------------------------

void normalBooking() {
    int movieChoice;

    printf("\n--- NORMAL BOOKING ---\n");
    printf("1.Moon Knight\n");
    printf("2. ASUR\n");
    printf("3. Interstellar\n");
    printf("Select a movie: ");
    scanf("%d", &movieChoice);

    if (movieChoice < 1 || movieChoice > 3) {
        printf("Invalid movie selection!\n");
        return;
    }

    reserveSeat(normalSeats[movieChoice - 1], 1, movieChoice);
}

//--------------------------------------------------
// ADVANCE BOOKING
//--------------------------------------------------

void advanceBooking() {
    int movieChoice;

    printf("\n--- ADVANCE BOOKING ---\n");
    printf("1. Breaking Bad\n");
    printf("2. Kantara\n");
    printf("Select upcoming movie: ");
    scanf("%d", &movieChoice);

    if (movieChoice < 1 || movieChoice > 2) {
        printf("Invalid movie selection!\n");
        return;
    }

    reserveSeat(advanceSeats[movieChoice - 1], 2, movieChoice);
}

//--------------------------------------------------
// SHOW AVAILABLE SEATS
//--------------------------------------------------

void showSeats(int *arr) {
    printf("\n------------- SCREEN -------------\n\n");

    for (int i = 1; i <= 100; i++) {
        if (arr[i] == 0)
            printf("%d ", i);
        else
            printf("* ");

        if (i % 10 == 0)
            printf("\n");
    }

    printf("\n");
}

//--------------------------------------------------
// SEAT BOOKING
//--------------------------------------------------

void reserveSeat(int *arr, int type, int movieChoice) {
    int seat, payOk;

    showSeats(arr);

    getchar(); // Clear buffer
    printf("Enter your name: ");
    char name[50];
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;

    printf("Enter phone number: ");
    char phone[15];
    scanf("%s", phone);

    printf("Select a seat (1-100): ");
    scanf("%d", &seat);

    if (seat < 1 || seat > 100) {
        printf("Invalid seat number!\n");
        return;
    }

    if (arr[seat] == 1) {
        printf("Seat already booked!\n");
        return;
    }

    payOk = payment();

    if (payOk == 0) {
        printf("Payment failed! Seat NOT booked.\n");
        return;
    }

    arr[seat] = 1;

    struct Booking b;
    strcpy(b.name, name);
    strcpy(b.phone, phone);
    b.seat = seat;
    b.id = bookingID++;

    if (type == 1)
        normalBookings[normalCount++] = b;
    else
        advanceBookings[advanceCount++] = b;

    printTicket(b, movieChoice, type);
}

//--------------------------------------------------
// PAYMENT SYSTEM
//--------------------------------------------------

int payment() {
    int choice;

    printf("\n--- PAYMENT OPTIONS ---\n");
    printf("1. Cash at Counter\n");
    printf("2. Card Payment\n");
    printf("3. UPI Payment\n");
    printf("Enter payment method: ");
    scanf("%d", &choice);

    // Cash payment always succeeds
    if (choice == 1)
        return 1;

    // Card payment
    if (choice == 2) {
        char card[20];

        printf("Enter 12-digit card number: ");
        scanf("%s", card);

        if (strlen(card) != 12) {
            printf("Invalid card number!\n");
            return 0;
        }

        char pin[10];
        printf("Enter card PIN: ");
        scanf("%s", pin);

        return 1;
    }

    // UPI Payment
    if (choice == 3) {
        char upi[50], pwd[20], otp[10];

        printf("Enter UPI ID: ");
        scanf("%s", upi);

        printf("Enter UPI Password: ");
        scanf("%s", pwd);

        printf("OTP sent to 2440 **** — Enter OTP: ");
        scanf("%s", otp);

        return 1;  // ANY OTP accepted
    }

    return 0;
}

//--------------------------------------------------
// PRINT TICKET
//--------------------------------------------------

void printTicket(struct Booking b, int movieChoice, int type) {
    printf("\n==================== TICKET BOOKED ====================\n");
    printf("Booking ID : %d\n", b.id);
    printf("Name       : %s\n", b.name);
    printf("Phone      : %s\n", b.phone);
    printf("Seat       : %d\n", b.seat);

    if (type == 1)
        printf("Movie      : %s\n", normalMovies[movieChoice - 1]);
    else
        printf("Upcoming Movie : %s\n", advanceMovies[movieChoice - 1]);

    printf("=======================================================\n");
}
