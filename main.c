/*Project: Movie Ticket Booking System (Seat-based)
Name: Sanidh Atreya
Registration No: 25BCE1602*/

#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#define columns 10
#define rows 5
#define maxSeats 50
#define ticketPrice 200.0

struct Booking{
    int bookingID, showNumber, seatCount, seats[maxSeats];
    char customerName[50];
    float totalAmount;
};

//List of all available shows in the form of an array
char *shows[] = {
    "1. Sam Bahadur",
    "2. Uri: The Surgical Strike",
    "3. Top Gun",
    "4. Shershaah",
    "5. The Ghazi Attack"
};

//List of all functions declared and used
void initializeSeats();
void displayShows();
void displaySeats(int showNumber);
void bookTicket();
void saveBookingToFile(struct Booking b);
void viewBooking();
void occupancyReport();

int main(){
    int choice;

    initializeSeats();

    while(1){
        printf("\n\t\t\t MOVIE TICKET BOOKING SYSTEM \t\t\t\n");
        printf("1. Display Shows\n");
        printf("2. Book Ticket\n");
        printf("3. View Booking\n");
        printf("4. Occupancy Report\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice){
        case 1:
            displayShows();
            break;
        case 2:
            bookTicket();
            break;
        case 3:
            viewBooking();
            break;
        case 4:
            occupancyReport();
            break;
        case 5:
            exit(0);
        default:
            printf("Invalid choice! Please enter a valid choice (1-5)\n");
        }
    }
}

void initializeSeats(){
    //Creates 5 files for each movie
    for (int i = 1; i <= 5; i++){
        char filename[30];
        sprintf(filename, "seats_show%d.txt", i);

        FILE *fp = fopen(filename, "r");
        if (fp == NULL){
            fp = fopen(filename, "w");
            //Prints fifty 0s each indicating a seat
            for (int i = 0; i < maxSeats; i++){
                fprintf(fp, "0 ");
            }
        }
        fclose(fp);
    }
}

void displayShows(){
    printf("\nAvailable Shows: \n");
    //Displays all the available shows
    for (int i = 0; i < 5; i++){
        printf("%s\n", shows[i]);
    }
}

void displaySeats(int showNumber) {
    char filename[30];
    sprintf(filename, "seats_show%d.txt", showNumber);

    FILE *fp = fopen(filename, "r");
    int seat;

    printf("\nSeat Layout (0=Available, 1=Booked)\n");
    //Shows the seats (available and booked) in the form of 5 * 10 matrix
    for (int i = 0; i < maxSeats; i++) {
        fscanf(fp, "%d", &seat);
        printf("%d ", seat);
        //Prints the seats in the next line after printing 10 seats in a row
        if ((i + 1) % columns == 0)
            printf("\n");
    }
    fclose(fp);
}

void bookTicket() {
    struct Booking b;
    static int id = 1001;

    displayShows();
    printf("\nPrice of 1 ticket: Rs. %.2f\n", ticketPrice);

    printf("Enter show number: ");
    scanf("%d", &b.showNumber);

    //To enter a valid show number as there are only 5 shows
    if (b.showNumber < 1 || b.showNumber > 5) {
        printf("Invalid show number! Please enter a valid show number.\n");
        return;
    }

    //Displays the show name based on user choice
    if(b.showNumber == 1){
        printf("\nMovie Chosen: Sam Bahadur\n");
    } else if(b.showNumber == 2){
        printf("\nMovie Chosen: Uri: The SurgicaL Strike\n");
    } else if(b.showNumber == 3){
        printf("\nMovie Chosen: Top Gun\n");
    } else if(b.showNumber == 4){
        printf("\nMovie Chosen: Shershaah\n");
    } else if(b.showNumber == 5){
        printf("\nMovie Chosen: The Ghazi Attack\n");
    }

    //Displays all the seats to the user
    displaySeats(b.showNumber);

    printf("Enter customer name: ");
    scanf("%s", b.customerName);

    printf("Enter number of seats: ");
    scanf("%d", &b.seatCount);

    //To keep the seat count entered in check (valid count)
    if (b.seatCount <= 0) {
        printf("Invalid seat count! Please enter a valid seat count.\n");
        return;
    }
    if(b.seatCount > maxSeats){
        printf("Number of seats exceeds maximum capacity!\n");
        return;
    }

    char filename[30];
    sprintf(filename, "seats_show%d.txt", b.showNumber);

    FILE *fp = fopen(filename, "r");
    int seats[maxSeats];

    for (int i = 0; i < maxSeats; i++)
        fscanf(fp, "%d", &seats[i]);
    fclose(fp);

    //Allows the user to choose desired seats
    for (int i = 0; i < b.seatCount; i++) {
        printf("Enter seat number (1-50): ");
        scanf("%d", &b.seats[i]);
        //To ensure seat number chosen is valid
        if (b.seats[i] < 1 || b.seats[i] > 50) {
            printf("Invalid seat number!\n");
            return;
        }
        if (seats[b.seats[i] - 1] == 1) {
            printf("Seat number %d already booked!\n", b.seats[i]);
            return;
        }
        seats[b.seats[i] - 1] = 1;
    }

    fp = fopen(filename, "w");
    for (int i = 0; i < maxSeats; i++)
        fprintf(fp, "%d ", seats[i]);
    fclose(fp);

    b.bookingID = id++;
    b.totalAmount = b.seatCount * ticketPrice;

    saveBookingToFile(b);
    //Confirms booking
    printf("\nBooking Successful!\n");
    printf("Booking ID: %d\n", b.bookingID);
    printf("Total Amount: %.2f\n", b.totalAmount);

    printf("\nUpdated Seat Layout:\n");
    displaySeats(b.showNumber);
}

void saveBookingToFile(struct Booking b) {
    FILE *fp = fopen("bookings.txt", "a");
    //Stored the below details permanently in the file bookings.txt
    fprintf(fp, "Booking ID: %d\nName: %s\nShow Number: %d\nSeat Count: %d\n", b.bookingID, b.customerName, b.showNumber, b.seatCount);

    for (int i = 0; i < b.seatCount; i++){
        fprintf(fp, "Seat Number: %d\n", b.seats[i]);
    }
    
    fprintf(fp, "Total Amount: %.2f\n", b.totalAmount);

    fclose(fp);
}

void viewBooking() {
    FILE *fp = fopen("bookings.txt", "r");
    int searchID;
    char line[200];
    //To search for a particular booking, the booking ID is required
    //Each booking ID is unique
    printf("Enter Booking ID: ");
    scanf("%d", &searchID);
    //If booking ID is not found, returns no bookings found
    if (fp == NULL) {
        printf("No bookings found.\n");
        return;
    }

    while (fgets(line, sizeof(line), fp)) {
        int id;
        sscanf(line, "Booking ID: %d", &id);

        if (id == searchID) {
            printf("Booking Found!\n%s", line);
            fgets(line, sizeof(line), fp);
            printf("%s", line);
            fclose(fp);
            return;
        }
    }

    printf("Booking not found.\n");
    fclose(fp);
}

void occupancyReport() {
    for (int s = 1; s <= 5; s++) {
        char filename[30];
        sprintf(filename, "seats_show%d.txt", s);

        FILE *fp = fopen(filename, "r");
        int seat;
        int booked = 0;
        //Checks for how many seats are booked for each movie
        for (int i = 0; i < maxSeats; i++) {
            fscanf(fp, "%d", &seat);
            if (seat == 1)
                booked++;
        }
        fclose(fp);
        //Displays the below information to the user for all the movies
        printf("\nShow %d Report:\n", s);
        printf("Total Seats: %d\n", maxSeats);
        printf("Booked Seats: %d\n", booked);
        printf("Available Seats: %d\n", maxSeats - booked);
        printf("Occupancy: %.2f%%\n",
               (booked * 100.0) / maxSeats);
    }
}