#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

static Singleton* instance = NULL;
static int instance_count = 0;

Singleton* getInstance(int data) {
    if (instance_count < MAX_INSTANCES) {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->data = data;
            instance_count++;
        }
    } else {
        printf("Cannot create more than %d instance(s)\n", MAX_INSTANCES);
    }
    return instance;
}

void destroyInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        instance_count = 0;
    }
}

// Problem: Implement a function to generate a random prime number between two given numbers

int isPrime(int num) {
    if (num <= 1) return 0;
    for (int i = 2; i * i <= num; i++) {
        if (num % i == 0) return 0;
    }
    return 1;
}

int generateRandomPrime(int min, int max) {
    srand(time(NULL));
    int randomNum;
    do {
        randomNum = min + rand() % (max - min + 1);
    } while (!isPrime(randomNum));
    return randomNum;
}

int main() {
    Singleton* singleton = getInstance(100);
    if (singleton != NULL) {
        printf("Singleton instance data: %d\n", singleton->data);
    }

    int randomPrime = generateRandomPrime(10, 50);
    printf("Random prime number between 10 and 50: %d\n", randomPrime);

    destroyInstance();
    return 0;
}