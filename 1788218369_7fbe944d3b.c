#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

void setValue(Singleton* singleton, int value) {
    singleton->value = value;
}

int getValue(Singleton* singleton) {
    return singleton->value;
}

// Problem: Generate a random number between 1 and 100 and ensure it's unique in the last 10 generated numbers

int main() {
    srand(time(0));
    Singleton* singleton = getInstance(0);
    int history[10] = {0};
    int last_index = 0;

    for (int i = 0; i < 100; i++) {
        int random_number = rand() % 100 + 1;
        int found = 0;

        for (int j = 0; j < 10; j++) {
            if (history[j] == random_number) {
                found = 1;
                break;
            }
        }

        if (!found) {
            setValue(singleton, random_number);
            history[last_index] = getValue(singleton);
            last_index = (last_index + 1) % 10;
            printf("Generated unique number: %d\n", random_number);
        } else {
            i--;
        }
    }

    return 0;
}