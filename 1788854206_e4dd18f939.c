#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int choice = rand() % 3;

    switch(choice) {
        case 0:
            // Singleton Pattern
            printf("Implementing Singleton Pattern\n");
            break;
        case 1:
            // Observer Pattern
            printf("Implementing Observer Pattern\n");
            break;
        case 2:
            // Factory Method Pattern
            printf("Implementing Factory Method Pattern\n");
            break;
    }

    return 0;
}