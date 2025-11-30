#include <stdio.h>
#include <string.h>

#define MAX 50

struct Package {
    int id;
    char name[50];
    float price;
    char destination[50];
};

struct Booking {
    int bookingId;
    char customerName[50];
    int packageId;
};

struct Package packages[MAX];
struct Booking bookings[MAX];
int packageCount = 0, bookingCount = 0;

void addPackage();
void viewPackages();
void removePackage();

void bookPackage();
void viewBookings();
void cancelBooking();

void savePackagesToFile();
void loadPackagesFromFile();
void saveBookingsToFile();
void loadBookingsFromFile();

int main() {
    int choice;

    loadPackagesFromFile();
    loadBookingsFromFile();

    do {
        printf("\n===== TRAVEL MANAGEMENT SYSTEM =====\n");
        printf("1. Add Travel Package\n");
        printf("2. View Packages\n");
        printf("3. Remove Package\n");
        printf("4. Book a Package\n");
        printf("5. View Bookings\n");
        printf("6. Cancel Booking\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addPackage(); break;
            case 2: viewPackages(); break;
            case 3: removePackage(); break;
            case 4: bookPackage(); break;
            case 5: viewBookings(); break;
            case 6: cancelBooking(); break;
            case 7:
                printf("Saving data & exiting...\n");
                savePackagesToFile();
                saveBookingsToFile();
                break;
            default:
                printf("Invalid choice! Try again.\n");
        }
    } while(choice != 7);

    return 0;
}

void addPackage() {
    printf("\nEnter Package ID: ");
    scanf("%d", &packages[packageCount].id);
    printf("Enter Package Name: ");
    scanf(" %[^\n]", packages[packageCount].name);
    printf("Enter Destination: ");
    scanf(" %[^\n]", packages[packageCount].destination);
    printf("Enter Price: ");
    scanf("%f", &packages[packageCount].price);

    packageCount++;
    savePackagesToFile();
    printf("Package added successfully!\n");
}

void viewPackages() {
    if(packageCount == 0) {
        printf("\nNo packages available!\n");
        return;
    }

    printf("\n==== AVAILABLE PACKAGES ====\n");
    for(int i = 0; i < packageCount; i++) {
        printf("\nPackage ID: %d", packages[i].id);
        printf("\nName: %s", packages[i].name);
        printf("\nDestination: %s", packages[i].destination);
        printf("\nPrice: %.2f\n", packages[i].price);
    }
}

void removePackage() {
    int id, index = -1;

    printf("\nEnter Package ID to Remove: ");
    scanf("%d", &id);

    for(int i = 0; i < packageCount; i++) {
        if(packages[i].id == id) {
            index = i;
            break;
        }
    }

    if(index == -1) {
        printf("Package not found!\n");
        return;
    }

    for(int i = index; i < packageCount - 1; i++) {
        packages[i] = packages[i + 1];
    }

    packageCount--;
    savePackagesToFile();
    printf("Package removed successfully!\n");
}

void bookPackage() {
    printf("\nEnter Booking ID: ");
    scanf("%d", &bookings[bookingCount].bookingId);

    printf("Enter Customer Name: ");
    scanf(" %[^\n]", bookings[bookingCount].customerName);

    printf("Enter Package ID to Book: ");
    scanf("%d", &bookings[bookingCount].packageId);

    int found = 0;
    for(int i = 0; i < packageCount; i++) {
        if(packages[i].id == bookings[bookingCount].packageId) {
            found = 1;
            break;
        }
    }

    if(!found) {
        printf("Invalid Package ID! Booking failed.\n");
        return;
    }

    bookingCount++;
    saveBookingsToFile();
    printf("Booking successful!\n");
}

void viewBookings() {
    if(bookingCount == 0) {
        printf("\nNo bookings found!\n");
        return;
    }

    printf("\n==== ALL BOOKINGS ====\n");
    for(int i = 0; i < bookingCount; i++) {
        printf("\nBooking ID: %d", bookings[i].bookingId);
        printf("\nCustomer Name: %s", bookings[i].customerName);
        printf("\nBooked Package ID: %d\n", bookings[i].packageId);
    }
}

void cancelBooking() {
    int id, index = -1;

    printf("\nEnter Booking ID to Cancel: ");
    scanf("%d", &id);

    for(int i = 0; i < bookingCount; i++) {
        if(bookings[i].bookingId == id) {
            index = i;
            break;
        }
    }

    if(index == -1) {
        printf("Booking not found!\n");
        return;
    }

    for(int i = index; i < bookingCount - 1; i++) {
        bookings[i] = bookings[i + 1];
    }

    bookingCount--;
    saveBookingsToFile();
    printf("Booking cancelled successfully!\n");
}

void savePackagesToFile() {
    FILE *fp = fopen("packages.txt", "w");
    for(int i = 0; i < packageCount; i++) {
        fprintf(fp, "%d|%s|%s|%.2f\n",
                packages[i].id,
                packages[i].name,
                packages[i].destination,
                packages[i].price);
    }
    fclose(fp);
}

void loadPackagesFromFile() {
    FILE *fp = fopen("packages.txt", "r");
    if(fp == NULL) return;

    while(fscanf(fp, "%d|%[^|]|%[^|]|%f\n",
                 &packages[packageCount].id,
                 packages[packageCount].name,
                 packages[packageCount].destination,
                 &packages[packageCount].price) != EOF) {
        packageCount++;
    }
    fclose(fp);
}

void saveBookingsToFile() {
    FILE *fp = fopen("bookings.txt", "w");
    for(int i = 0; i < bookingCount; i++) {
        fprintf(fp, "%d|%s|%d\n",
                bookings[i].bookingId,
                bookings[i].customerName,
                bookings[i].packageId);
    }
    fclose(fp);
}

void loadBookingsFromFile() {
    FILE *fp = fopen("bookings.txt", "r");
    if(fp == NULL) return;

    while(fscanf(fp, "%d|%[^|]|%d\n",
                 &bookings[bookingCount].bookingId,
                 bookings[bookingCount].customerName,
                 &bookings[bookingCount].packageId) != EOF) {
        bookingCount++;
    }
    fclose(fp);
#include <stdio.h>
#include <string.h>

#define MAX 50

struct Package {
    int id;
    char name[50];
    float price;
    char destination[50];
};

struct Booking {
    int bookingId;
    char customerName[50];
    int packageId;
};

struct Package packages[MAX];
struct Booking bookings[MAX];
int packageCount = 0, bookingCount = 0;

void addPackage();
void viewPackages();
void removePackage();

void bookPackage();
void viewBookings();
void cancelBooking();

void savePackagesToFile();
void loadPackagesFromFile();
void saveBookingsToFile();
void loadBookingsFromFile();

int main() {
    int choice;

    loadPackagesFromFile();
    loadBookingsFromFile();

    do {
        printf("\n===== TRAVEL MANAGEMENT SYSTEM =====\n");
        printf("1. Add Travel Package\n");
        printf("2. View Packages\n");
        printf("3. Remove Package\n");
        printf("4. Book a Package\n");
        printf("5. View Bookings\n");
        printf("6. Cancel Booking\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addPackage(); break;
            case 2: viewPackages(); break;
            case 3: removePackage(); break;
            case 4: bookPackage(); break;
            case 5: viewBookings(); break;
            case 6: cancelBooking(); break;
            case 7:
                printf("Saving data & exiting...\n");
                savePackagesToFile();
                saveBookingsToFile();
                break;
            default:
                printf("Invalid choice! Try again.\n");
        }
    } while(choice != 7);

    return 0;
}

void addPackage() {
    printf("\nEnter Package ID: ");
    scanf("%d", &packages[packageCount].id);
    printf("Enter Package Name: ");
    scanf(" %[^\n]", packages[packageCount].name);
    printf("Enter Destination: ");
    scanf(" %[^\n]", packages[packageCount].destination);
    printf("Enter Price: ");
    scanf("%f", &packages[packageCount].price);

    packageCount++;
    savePackagesToFile();
    printf("Package added successfully!\n");
}

void viewPackages() {
    if(packageCount == 0) {
        printf("\nNo packages available!\n");
        return;
    }

    printf("\n==== AVAILABLE PACKAGES ====\n");
    for(int i = 0; i < packageCount; i++) {
        printf("\nPackage ID: %d", packages[i].id);
        printf("\nName: %s", packages[i].name);
        printf("\nDestination: %s", packages[i].destination);
        printf("\nPrice: %.2f\n", packages[i].price);
    }
}

void removePackage() {
    int id, index = -1;

    printf("\nEnter Package ID to Remove: ");
    scanf("%d", &id);

    for(int i = 0; i < packageCount; i++) {
        if(packages[i].id == id) {
            index = i;
            break;
        }
    }

    if(index == -1) {
        printf("Package not found!\n");
        return;
    }

    for(int i = index; i < packageCount - 1; i++) {
        packages[i] = packages[i + 1];
    }

    packageCount--;
    savePackagesToFile();
    printf("Package removed successfully!\n");
}

void bookPackage() {
    printf("\nEnter Booking ID: ");
    scanf("%d", &bookings[bookingCount].bookingId);

    printf("Enter Customer Name: ");
    scanf(" %[^\n]", bookings[bookingCount].customerName);

    printf("Enter Package ID to Book: ");
    scanf("%d", &bookings[bookingCount].packageId);

    int found = 0;
    for(int i = 0; i < packageCount; i++) {
        if(packages[i].id == bookings[bookingCount].packageId) {
            found = 1;
            break;
        }
    }

    if(!found) {
        printf("Invalid Package ID! Booking failed.\n");
        return;
    }

    bookingCount++;
    saveBookingsToFile();
    printf("Booking successful!\n");
}

void viewBookings() {
    if(bookingCount == 0) {
        printf("\nNo bookings found!\n");
        return;
    }

    printf("\n==== ALL BOOKINGS ====\n");
    for(int i = 0; i < bookingCount; i++) {
        printf("\nBooking ID: %d", bookings[i].bookingId);
        printf("\nCustomer Name: %s", bookings[i].customerName);
        printf("\nBooked Package ID: %d\n", bookings[i].packageId);
    }
}

void cancelBooking() {
    int id, index = -1;

    printf("\nEnter Booking ID to Cancel: ");
    scanf("%d", &id);

    for(int i = 0; i < bookingCount; i++) {
        if(bookings[i].bookingId == id) {
            index = i;
            break;
        }
    }

    if(index == -1) {
        printf("Booking not found!\n");
        return;
    }

    for(int i = index; i < bookingCount - 1; i++) {
        bookings[i] = bookings[i + 1];
    }

    bookingCount--;
    saveBookingsToFile();
    printf("Booking cancelled successfully!\n");
}

void savePackagesToFile() {
    FILE *fp = fopen("packages.txt", "w");
    for(int i = 0; i < packageCount; i++) {
        fprintf(fp, "%d|%s|%s|%.2f\n",
                packages[i].id,
                packages[i].name,
                packages[i].destination,
                packages[i].price);
    }
    fclose(fp);
}

void loadPackagesFromFile() {
    FILE *fp = fopen("packages.txt", "r");
    if(fp == NULL) return;

    while(fscanf(fp, "%d|%[^|]|%[^|]|%f\n",
                 &packages[packageCount].id,
                 packages[packageCount].name,
                 packages[packageCount].destination,
                 &packages[packageCount].price) != EOF) {
        packageCount++;
    }
    fclose(fp);
}

void saveBookingsToFile() {
    FILE *fp = fopen("bookings.txt", "w");
    for(int i = 0; i < bookingCount; i++) {
        fprintf(fp, "%d|%s|%d\n",
                bookings[i].bookingId,
                bookings[i].customerName,
                bookings[i].packageId);
    }
    fclose(fp);
}

void loadBookingsFromFile() {
    FILE *fp = fopen("bookings.txt", "r");
    if(fp == NULL) return;

    while(fscanf(fp, "%d|%[^|]|%d\n",
                 &bookings[bookingCount].bookingId,
                 bookings[bookingCount].customerName,
                 &bookings[bookingCount].packageId) != EOF) {
        bookingCount++;
    }
    fclose(fp);
}