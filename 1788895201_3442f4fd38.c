#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define Singleton static
Singleton int* getInstance() {
    static int instance = 0;
    return &instance;
}

int main() {
    srand(time(0));
    int* instance = getInstance();
    *instance = rand() % 100;
    printf("Random Number: %d\n", *instance);
    return 0;
}