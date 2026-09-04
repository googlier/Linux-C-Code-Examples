#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
typedef struct {
    int value;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton instance;
    return &instance;
}

void setSingletonValue(int value) {
    getSingletonInstance()->value = value;
}

int getSingletonValue() {
    return getSingletonInstance()->value;
}

int main() {
    srand(time(NULL));

    int randomValue = rand() % 100;

    setSingletonValue(randomValue);

    printf("Singleton Value: %d\n", getSingletonValue());

    return 0;
}