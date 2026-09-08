#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int newData) {
    static int created = 0;
    if (created < MAX_INSTANCES) {
        Singleton *s = (Singleton*)malloc(sizeof(Singleton));
        s->data = newData;
        s->instance = s;
        created++;
        return s;
    } else {
        return getInstance(newData);
    }
}

// Problem: Generate a random number and ensure it is not already used

int main() {
    srand(time(NULL));
    int randomNumbers[100];
    int i, num, isUsed;

    for (i = 0; i < 100; i++) {
        do {
            num = rand() % 1000;
            isUsed = 0;
            for (int j = 0; j < i; j++) {
                if (randomNumbers[j] == num) {
                    isUsed = 1;
                    break;
                }
            }
        } while (isUsed);
        randomNumbers[i] = num;
    }

    Singleton *singleton = getInstance(randomNumbers[0]);
    printf("Singleton data: %d\n", singleton->data);

    return 0;
}