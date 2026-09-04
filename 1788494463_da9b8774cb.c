#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int choice = rand() % 3 + 1;

    switch (choice) {
        case 1:
            printf("Implementing Singleton Pattern\n");
            // Singleton Pattern Code
            break;
        case 2:
            printf("Implementing Factory Pattern\n");
            // Factory Pattern Code
            break;
        case 3:
            printf("Implementing Observer Pattern\n");
            // Observer Pattern Code
            break;
    }

    return 0;
}