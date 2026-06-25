//RAMYA SRI BOJJA
//24241A05JS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 20
#define NAME_LEN 20

char stack[MAX][NAME_LEN];
char queue[MAX][NAME_LEN];
char tempStack[MAX][NAME_LEN];

int top = -1;
int front = 0, rear = -1, count = 0;
int tempTop = -1;

void showParkingLot();
void parkCar(char name[]);
void removeCar(char name[]);
void showQueue();

int main() {
    int choice;
    char name[NAME_LEN];

    while (1) {
        printf("\n--- Parking Lot Menu ---\n");
        printf("1. Park Car\n2. Remove Car\n3. Show Parking Lot\n4. Show Waiting Queue\n5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter car name: ");
                scanf("%s", name);
                parkCar(name);
                break;
            case 2:
                printf("Enter car name to remove: ");
                scanf("%s", name);
                removeCar(name);
                break;
            case 3:
                showParkingLot();
                break;
            case 4:
                showQueue();
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}

void parkCar(char name[]) {
    if (top < MAX - 1) {
        top++;
        strcpy(stack[top], name);
        printf("Car %s parked.\n", name);
    } else {
        printf("Parking full. Car %s added to waiting queue.\n", name);
        if (count < MAX) {
            rear = (rear + 1) % MAX;
            strcpy(queue[rear], name);
            count++;
        } else {
            printf("Waiting queue full. Cannot park car %s.\n", name);
        }
    }
}

void removeCar(char name[]) {
    int found = 0;

    while (top >= 0) {
        if (strcmp(stack[top], name) == 0) {
            top--;
            found = 1;
            printf("Car %s left the parking lot.\n", name);
            break;
        } else {
            tempTop++;
            strcpy(tempStack[tempTop], stack[top]);
            top--;
        }
    }

    while (tempTop >= 0) {
        top++;
        strcpy(stack[top], tempStack[tempTop]);
        tempTop--;
    }

    if (found && count > 0) {
        strcpy(stack[++top], queue[front]);
        printf("Car %s moved from queue to parking lot.\n", queue[front]);
        front = (front + 1) % MAX;
        count--;
    }

    if (!found) {
        printf("Car %s not found in the parking lot.\n", name);
    }
}

void showParkingLot() {
    printf("Current parking lot: ");
    for (int i = 0; i <= top; i++) {
        printf("%s ", stack[i]);
    }
    printf("\n");
}

void showQueue() {
    printf("Waiting queue: ");
    int i = front, c = count;
    while (c > 0) {
        printf("%s ", queue[i]);
        i = (i + 1) % MAX;
        c--;
    }
    printf("\n");
}
