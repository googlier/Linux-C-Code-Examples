#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int choice = rand() % 2;

    if (choice == 0) {
        printf("Design Pattern: Singleton\n");
        printf("Implement a Singleton pattern to create a single instance of a class.\n");
    } else {
        printf("Design Pattern: Observer\n");
        printf("Implement an Observer pattern to create a system where objects can subscribe to and receive notifications from a subject.\n");
    }

    return 0;
}