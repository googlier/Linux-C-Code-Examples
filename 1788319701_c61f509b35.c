#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
static int instance = 0;

int getInstance() {
    if (instance == 0) {
        instance = 1;
    }
    return instance;
}

// Problem: Generate a random number between 1 and 100 and ensure it is unique

int generateUniqueRandomNumber(int *usedNumbers, int size) {
    int randomNumber;
    do {
        randomNumber = rand() % 100 + 1;
    } while (isNumberUsed(usedNumbers, size, randomNumber));
    return randomNumber;
}

int isNumberUsed(int *array, int size, int number) {
    for (int i = 0; i < size; i++) {
        if (array[i] == number) {
            return 1;
        }
    }
    return 0;
}

int main() {
    srand(time(0));
    int usedNumbers[10] = {0};
    int uniqueRandomNumber = generateUniqueRandomNumber(usedNumbers, 10);
    printf("Unique Random Number: %d\n", uniqueRandomNumber);
    return 0;
}