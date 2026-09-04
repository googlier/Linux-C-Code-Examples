#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static int instance = 0;
static int value = 0;

int getInstance() {
    if (instance == 0) {
        instance = 1;
        value = rand() % 100;
    }
    return value;
}

int main() {
    srand(time(NULL));
    int result = getInstance();
    printf("Random Value: %d\n", result);
    return 0;
}