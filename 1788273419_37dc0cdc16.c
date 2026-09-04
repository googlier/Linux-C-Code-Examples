#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int choice = rand() % 3;

    if (choice == 0) {
        printf("Design Pattern: Singleton\n");
        // Implement Singleton pattern
    } else if (choice == 1) {
        printf("Design Pattern: Observer\n");
        // Implement Observer pattern
    } else {
        printf("Design Pattern: Factory\n");
        // Implement Factory pattern
    }

    return 0;
}