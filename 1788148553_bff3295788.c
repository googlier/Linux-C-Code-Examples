#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int choice = rand() % 3 + 1;

    switch (choice) {
        case 1:
            // Strategy Pattern
            int x = rand() % 100;
            printf("Using Strategy Pattern: %d\n", x);
            break;
        case 2:
            // Singleton Pattern
            int y = rand() % 200;
            printf("Using Singleton Pattern: %d\n", y);
            break;
        case 3:
            // Observer Pattern
            int z = rand() % 300;
            printf("Using Observer Pattern: %d\n", z);
            break;
    }

    return 0;
}