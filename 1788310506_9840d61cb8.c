#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void setValue(Singleton* instance, int value) {
    instance->value = value;
}

int getValue(Singleton* instance) {
    return instance->value;
}

int main() {
    srand(time(NULL));

    int numbers[MAX];
    for (int i = 0; i < MAX; i++) {
        numbers[i] = rand() % 100;
    }

    Singleton* singleton = getInstance();
    setValue(singleton, 0);

    for (int i = 0; i < MAX; i++) {
        if (numbers[i] % 2 == 0) {
            setValue(singleton, getValue(singleton) + numbers[i]);
        }
    }

    printf("Sum of even numbers: %d\n", getValue(singleton));

    return 0;
}