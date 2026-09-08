#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int instance = 0;

int getInstance() {
    if (instance == 0) {
        instance = 1;
        srand(time(0));
    }
    return rand();
}

int main() {
    int randomValue = getInstance();
    printf("Random Value: %d\n", randomValue);
    return 0;
}