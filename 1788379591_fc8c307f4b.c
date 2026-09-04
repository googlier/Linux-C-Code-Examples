#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design pattern: Singleton
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Problem: Generate a random number and ensure it's unique in a given range
int main() {
    srand(time(0));
    int range = 100;
    int uniqueNumber = -1;

    while (uniqueNumber == -1) {
        int randomNumber = rand() % range;
        Singleton* singleton = getInstance();
        if (randomNumber != singleton->value) {
            uniqueNumber = randomNumber;
        }
    }

    printf("Unique number: %d\n", uniqueNumber);

    return 0;
}