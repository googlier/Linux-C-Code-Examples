#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

static Singleton* instance = NULL;
static int instances_created = 0;

Singleton* getSingletonInstance(int value) {
    if (instances_created < MAX_INSTANCES) {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            if (instance == NULL) {
                fprintf(stderr, "Memory allocation failed\n");
                exit(1);
            }
            instance->value = value;
            instances_created++;
        } else {
            instance->value = value;
        }
    } else {
        fprintf(stderr, "Max instances reached\n");
        exit(1);
    }
    return instance;
}

// Problem: Implement a function to generate and return a random number between 1 and 100
int getRandomNumber() {
    srand(time(NULL));
    return rand() % 100 + 1;
}

int main() {
    int randomNumber = getRandomNumber();
    Singleton* singleton = getSingletonInstance(randomNumber);
    printf("Singleton Value: %d\n", singleton->value);
    return 0;
}