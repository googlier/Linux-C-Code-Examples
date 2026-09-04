#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int instance = -1;

int getInstance() {
    if (instance == -1) {
        instance = 0;
        for (int i = 0; i < 1000000; i++) {
            instance += i;
        }
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    if (choice == 0) {
        printf("Singleton instance: %d\n", getInstance());
    } else {
        printf("Not using Singleton pattern\n");
    }

    return 0;
}