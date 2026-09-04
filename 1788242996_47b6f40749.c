#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int choice = rand() % 3 + 1;

    if (choice == 1) {
        printf("Implement Singleton Pattern\n");
        // Add code to implement Singleton Pattern
    } else if (choice == 2) {
        printf("Implement Observer Pattern\n");
        // Add code to implement Observer Pattern
    } else {
        printf("Implement Factory Pattern\n");
        // Add code to implement Factory Pattern
    }

    return 0;
}