#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int instance = 0;

int getInstance() {
    if(instance == 0) {
        instance = 1;
        printf("Instance created\n");
    } else {
        printf("Instance already created\n");
    }
    return instance;
}

int main() {
    srand(time(0));
    int choice = rand() % 2;

    if(choice == 0) {
        getInstance();
    } else {
        getInstance();
    }

    return 0;
}