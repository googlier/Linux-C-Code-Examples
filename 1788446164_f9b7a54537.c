#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

// Singleton Class
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Function to set value
void setValue(int val) {
    getInstance()->value = val;
}

// Function to get value
int getValue() {
    return getInstance()->value;
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    setValue(randomValue);
    printf("Random Value: %d\n", getValue());
    return 0;
}