#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int instance = -1;

int getInstance() {
    if (instance == -1) {
        instance = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    printf("Random Instance: %d\n", getInstance());
    return 0;
}