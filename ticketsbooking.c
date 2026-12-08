#include <stdio.h>
#include <string.h>

#define BUS_FILE "buses.txt"
#define BOOK_FILE "bookings.txt"


// Rumana

void viewBuses()
{
    FILE *fp = fopen(BUS_FILE, "r");
    int id, seats;
    char name[50], source[30], destination[30];
    float fare;

    if (fp == NULL)
    {
        printf("\nBus file not found!\n");
        return;
    }

    printf("\n======== AVAILABLE BUSES =======\n");

    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%29[^|]|%f|%d",
                  &id, name, source, destination, &fare, &seats) == 6)
    {
        int available = seats - bookedSeats(id);

        printf("\nBus ID: %d", id);
        printf("\nBus Name: %s", name);
        printf("\nRoute: %s to %s", source, destination);
        printf("\nFare: %.2f", fare);
        printf("\nAvailable Seats: %d\n", available);
    }

    fclose(fp);
}

int seatTaken(int busID, int seatNo)
{
    FILE *fp = fopen(BOOK_FILE, "r");
    int id, seat, bookingID;
    char name[50], phone[20], status[15];

    if (fp == NULL)
        return 0;

    while (fscanf(fp, "%d|%49[^|]|%19[^|]|%d|%d|%14s",
                  &bookingID, name, phone, &id, &seat, status) == 6)
    {
        if (id == busID && seat == seatNo &&
            strcmp(status, "BOOKED") == 0)
        {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

void cancelBooking()
{
    FILE *fp = fopen(BOOK_FILE, "r");
    FILE *temp = fopen("temp.txt", "w");

    int bookingID, oldID, busID, seatNo, found = 0;
    char name[50], phone[20], status[15];

    if (fp == NULL || temp == NULL)
    {
        printf("\nFile Error!\n");
        if (fp != NULL) fclose(fp);
        if (temp != NULL) fclose(temp);
        return;
    }

    printf("\nEnter Passenger ID: ");
    scanf("%d", &bookingID);

    while (fscanf(fp, "%d|%49[^|]|%19[^|]|%d|%d|%14s",
                  &oldID, name, phone, &busID, &seatNo, status) == 6)
    {
        if (oldID == bookingID &&
            strcmp(status, "BOOKED") == 0)
        {
            fprintf(temp, "%d|%s|%s|%d|%d|CANCELLED\n",
                    oldID, name, phone, busID, seatNo);
            found = 1;
        }

         else
        {
            fprintf(temp, "%d|%s|%s|%d|%d|%s\n",
                    oldID, name, phone, busID, seatNo, status);
        }
    }

    fclose(fp);
    fclose(temp);

    remove(BOOK_FILE);
    rename("temp.txt", BOOK_FILE);

    if (found)
        printf("\nBooking Cancelled Successfully!\n");
    else
        printf("\nBooking ID Not Found or Already Cancelled!\n");
}



//NILOY

void viewBookings()
{
    FILE *fp = fopen(BOOK_FILE, "r");
    int id, busID, seatNo;
    char name[50], phone[20], status[15];

    if (fp == NULL)
    {
        printf("\nNo Booking Records Found!\n");
        return;
    }

    printf("\n======== PASSENGER DETAILS ========\n");

    while (fscanf(fp, "%d|%49[^|]|%19[^|]|%d|%d|%14s",
                  &id, name, phone, &busID, &seatNo, status) == 6)
    {
        printf("\nPassenger ID: %d", id);
        printf("\nName: %s", name);
        printf("\nPhone: %s", phone);
        printf("\nBus ID: %d", busID);
        printf("\nSeat Number: %d", seatNo);
        printf("\nStatus: %s\n", status);
    }

    fclose(fp);
}



void bookTicket()
{
    FILE *fp;
    int busID, seatNo, totalSeats, id, seats;
    int bookingID = 1001;
    char name[50], phone[20];
    char busName[50], source[30], destination[30];
    float fare;
    int found = 0;

    viewBuses();

    printf("\nEnter Bus ID: ");
    scanf("%d", &busID);

    FILE *bus = fopen(BUS_FILE, "r");

    if (bus == NULL)
        return;

    while (fscanf(bus, "%d|%49[^|]|%29[^|]|%29[^|]|%f|%d",
                  &id, busName, source, destination, &fare, &seats) == 6)
    {
        if (id == busID)
        {
            totalSeats = seats;
            found = 1;
            break;
        }
    }

    fclose(bus);

    if (found == 0)
    {
        printf("\nBus Not Found!\n");
        return;
    }

    printf("Enter Seat Number (1-%d): ", totalSeats);
    scanf("%d", &seatNo);

    if (seatNo < 1 || seatNo > totalSeats ||
        seatTaken(busID, seatNo))
    {
        printf("\nInvalid or Already Booked Seat!\n");
        return;
    }

    printf("Enter Passenger Name: ");
    scanf(" %49[^\n]", name);

    printf("Enter Phone Number: ");
    scanf(" %19s", phone);

    fp = fopen(BOOK_FILE, "r");

    if (fp != NULL)
    {
        int oldID, oldBus, oldSeat;
        char oldName[50], oldPhone[20], status[15];

        while (fscanf(fp, "%d|%49[^|]|%19[^|]|%d|%d|%14s",
                      &oldID, oldName, oldPhone,
                      &oldBus, &oldSeat, status) == 6)
        {
            if (oldID >= bookingID)
                bookingID = oldID + 1;
        }

        fclose(fp);
    }

    fp = fopen(BOOK_FILE, "a");

    if (fp == NULL)
    {
        printf("Booking file error!\n");
        return;
    }

    fprintf(fp, "%d|%s|%s|%d|%d|BOOKED\n",
            bookingID, name, phone, busID, seatNo);

    fclose(fp);

    printf("\nTicket Booked Successfully!");
    printf("\nPassenger ID: %d\n", bookingID);
}


       // Jia


int bookedSeats(int busID)
{
    FILE *fp = fopen(BOOK_FILE, "r");
    int id, seat, bookingID, count = 0;
    char name[50], phone[20], status[15];

    if (fp == NULL)
        return 0;

    while (fscanf(fp, "%d|%49[^|]|%19[^|]|%d|%d|%14s",
                  &bookingID, name, phone, &id, &seat, status) == 6)
    {
        if (id == busID && strcmp(status, "BOOKED") == 0)
            count++;
    }

    fclose(fp);
    return count;
}

void bookingStatistics()
{
    FILE *fp = fopen(BOOK_FILE, "r");
    int id, busID, seatNo;
    int total = 0, cancelled = 0;
    char name[50], phone[20], status[15];

    if (fp == NULL)
    {
        printf("\nNo Booking Records Found!\n");
        return;
    }

    while (fscanf(fp, "%d|%49[^|]|%19[^|]|%d|%d|%14s",
                  &id, name, phone, &busID, &seatNo, status) == 6)
    {
        total++;

        if (strcmp(status, "CANCELLED") == 0)
            cancelled++;
    }

    fclose(fp);

    printf("\nTotal Bookings: %d", total);
    printf("\nCancelled Bookings: %d", cancelled);
    printf("\nActive Bookings: %d\n", total - cancelled);
}


//Rafin

void addBus()
{
    FILE *fp = fopen(BUS_FILE, "a");
    int id, seats;
    char name[50], source[30], destination[30];
    float fare;

    if (fp == NULL)
    {
        printf("File opening failed!\n");
        return;
    }

    printf("\nEnter Bus ID: ");
    scanf("%d", &id);

    printf("Enter Bus Name: ");
    scanf(" %49[^\n]", name);

    printf("Enter Source: ");
    scanf(" %29[^\n]", source);

    printf("Enter Destination: ");
    scanf(" %29[^\n]", destination);

    printf("Enter Ticket Fare: ");
    scanf("%f", &fare);

    printf("Enter Total Seats: ");
    scanf("%d", &seats);

    fprintf(fp, "%d|%s|%s|%s|%.2f|%d\n",
            id, name, source, destination, fare, seats);

    fclose(fp);

    printf("\nBus Added Successfully!\n");
}

void adminPanel()
{
    char username[30], password[30];
    int choice;

    printf("\nEnter Admin Username: ");
    scanf("%29s", username);

    printf("Enter Admin Password: ");
    scanf("%29s", password);

    if (strcmp(username, "admin") != 0 ||
        strcmp(password, "admin123") != 0)
    {
        printf("\nInvalid Login!\n");
        return;
    }

    printf("\nAdmin Login Successful!\n");

    while (1)
    {
        printf("\n====== ADMIN PANEL ======");
        printf("\n1. Add Bus");
        printf("\n2. View Passenger Details");
        printf("\n3. View Booking Statistics");
        printf("\n4. Logout");
        printf("\nEnter Choice: ");
        scanf("%d", &choice);

        if (choice == 1)
            addBus();
        else if (choice == 2)
            viewBookings();
        else if (choice == 3)
            bookingStatistics();
        else if (choice == 4)
            break;
        else
            printf("\nInvalid Choice!\n");
    }
}



int main()
{
    int choice, passengerChoice;

    while (1)
    {
        printf("\n================================");
        printf("\n     BUS TICKET RESERVATION");
        printf("\n================================");
        printf("\n1. Passenger Panel");
        printf("\n2. Admin Panel");
        printf("\n3. Exit");
        printf("\n================================");
        printf("\nEnter Choice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            while (1)
            {
                printf("\n======= PASSENGER PANEL ========");
                printf("\n1. View Buses");
                printf("\n2. Book Ticket");
                printf("\n3. Cancel Booking");
                printf("\n4. Exit");
                printf("\n================================");
                printf("\nEnter Choice: ");
                scanf("%d", &passengerChoice);

                if (passengerChoice == 1)
                    viewBuses();
                else if (passengerChoice == 2)
                    bookTicket();
                else if (passengerChoice == 3)
                    cancelBooking();
                else if (passengerChoice == 4)
                    break;
                else
                    printf("\nInvalid Choice!\n");
            }
        }
        else if (choice == 2)
            adminPanel();
        else if (choice == 3)
        {
            printf("\n Thank You!\n");
            break;
        }
        else
            printf("\nInvalid Choice!\n");
    }

    return 0;
}
