#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int instance = 0;

int getInstance() {
    if (instance == 0) {
        instance = 1;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100;
    printf("Random Number: %d\n", randomNumber);
    printf("Singleton Instance: %d\n", getInstance());
    return 0;
}