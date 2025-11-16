/// Proyek Akhir Kelompok 7

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PATIENTS 100
#define MAX_ROOMS 20
#define MAX_DOCTORS 10

typedef struct {
    char name[50];
    char birthdate[20];
    char illness[100];
    char assignedDoctor[50];
    int roomNumber;
    char roomClass[20];
    int checkedIn;
} Patient;

Patient patients[MAX_PATIENTS];

typedef struct {
    int roomNumber;
    char roomClass[20];
    int available;
} Room;

Room rooms[MAX_ROOMS] = {
    {0, "VIP", 1}, {1, "VIP", 1}, {2, "General", 1}, {3, "General", 1},
    {4, "General", 1}, {5, "Semi-Private", 1}, {6, "Semi-Private", 1},
    {7, "Private", 1}, {8, "Private", 1}, {9, "Private", 1}, {10, "VIP", 1},
    {11, "General", 1}, {12, "General", 1}, {13, "General", 1}, {14, "Semi-Private", 1},
    {15, "Semi-Private", 1}, {16, "Private", 1}, {17, "Private", 1}, {18, "Private", 1}, {19, "VIP", 1}
};

char *doctors[MAX_DOCTORS] = {"Dr. Doni", "Dr. Agus", "Dr. Andi", "Dr. Soobin", "Dr. Zen", 
"Dr. Frank",  "Dr. Harry", "Dr. Ron", "Dr. Zen",  "Dr. Hermione"};

void visitor();
void patient();
void checkIn();
void checkOut();
int findPatient(char *name);
void displayAvailableRooms(char *roomClass);
int chooseRoom(char *roomClass);
char* assignDoctor();

int main() {
    int choice;

    while (1) {
        printf("Welcome to Hospital Management System\n");
        printf("1. Visitor\n");
        printf("2. Patient\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                visitor();
                break;
            case 2:
                patient();
                break;
            case 3:
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid option. Try again.\n");
        }
    }
}

void visitor() {
    char patientName[50];
    printf("Enter patient's name: ");
    
    getchar ();
    fgets (patientName, 50, stdin);

    int index = findPatient(patientName);
    if (index != -1 && patients[index].checkedIn) {
        printf("Patient found: %s, Room: %d (%s)\n", patients[index].name, patients[index].roomNumber, patients[index].roomClass);
    } else {
        printf("No one is there.\n");
    }
}

void patient() {
    int choice;
    printf("1. Check-in\n");
    printf("2. Check-out\n");
    printf("Choose an option: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            checkIn();
            break;
        case 2:
            checkOut();
            break;
        default:
            printf("Invalid option. Try again.\n");
    }
}

void checkIn() {
    int index = -1;
    for (int i = 0; i < MAX_PATIENTS; i++) {
        if (!patients[i].checkedIn) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("No available slots for new patients.\n");
        return;
    }

    char roomClass[20];
    int roomNumber;

    printf("Enter room class (VIP, General, Semi-Private, Private): ");
    scanf("%s", roomClass);
    displayAvailableRooms(roomClass);
    roomNumber = chooseRoom(roomClass);

    while (roomNumber == -1) {
        printf("Invalid choice or no available rooms. Choose an available room:\n");
        displayAvailableRooms(roomClass);
        roomNumber = chooseRoom(roomClass);
    }

    patients[index].roomNumber = roomNumber;
    strcpy(patients[index].roomClass, roomClass);
    rooms[roomNumber].available = 0;
    
    getchar ();

    printf("Enter patient's name: ");
    fgets (patients[index].name, sizeof(patients[index].name), stdin);
    printf("Enter patient's birthdate: ");
    fgets (patients[index].birthdate, sizeof(patients[index].birthdate), stdin);
    printf("Enter patient's illness: ");
    fgets (patients[index].illness, sizeof(patients[index].illness), stdin);

    strcpy(patients[index].assignedDoctor, assignDoctor());

    patients[index].checkedIn = 1;
    printf("Patient checked in successfully. Room number: %d (%s), Assigned doctor: %s\n", roomNumber, roomClass, patients[index].assignedDoctor);
}

void checkOut() {
    char patientName[50];
    printf("Enter patient's name: ");
    scanf("%s", patientName);

    int index = findPatient(patientName);
    if (index != -1 && patients[index].checkedIn) {
        printf("Patient found: %s\n", patients[index].name);
        printf("Assigned doctor: %s\n", patients[index].assignedDoctor);

        patients[index].checkedIn = 0;
        rooms[patients[index].roomNumber].available = 1;
        printf("Patient checked out successfully.\n");
    } else {
        printf("No such patient found.\n");
    }
}

int findPatient(char *name) {
    for (int i = 0; i < MAX_PATIENTS; i++) {
        if (patients[i].checkedIn && strcmp(patients[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void displayAvailableRooms(char *roomClass) {
    printf("Available rooms in %s class:\n", roomClass);
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].available && strcmp(rooms[i].roomClass, roomClass) == 0) {
            printf("Room %d\n", rooms[i].roomNumber);
        }
    }
}

int chooseRoom(char *roomClass) {
    int roomNumber;
    printf("Choose a room number: ");
    scanf("%d", &roomNumber);

    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].roomNumber == roomNumber && rooms[i].available && strcmp(rooms[i].roomClass, roomClass) == 0) {
            return roomNumber;
        }
    }
    return -1;
}

char* assignDoctor() {
    int doctorIndex = rand() % MAX_DOCTORS;
    return doctors[doctorIndex];
}
