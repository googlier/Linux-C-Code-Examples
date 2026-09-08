#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int instance = 0;
int* getInstance() {
    if(instance == 0) {
        instance = 1;
        return &instance;
    } else {
        return NULL;
    }
}

// Problem: Generate a random number between 1 and 100, and print it if it's even

int main() {
    srand(time(0));
    int num = rand() % 100 + 1;

    int* singleton = getInstance();
    if(singleton != NULL) {
        if(num % 2 == 0) {
            printf("Random even number: %d\n", num);
        }
    }

    return 0;
}