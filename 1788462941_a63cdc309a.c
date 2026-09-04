#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
int instance_count = 0;

// Singleton Class
typedef struct {
    int data;
} Singleton;

Singleton* getInstance(int data) {
    if (instance_count < MAX_INSTANCES) {
        static Singleton instance;
        instance.data = data;
        instance_count++;
        return &instance;
    } else {
        return NULL;
    }
}

// Problem: Implement a function to generate a random number between 1 and n using the Singleton Design Pattern

int generateRandomNumber(int n) {
    if (n <= 0) return -1;
    srand(time(NULL));
    Singleton* instance = getInstance(rand() % 100);
    if (instance == NULL) return -1;
    return (instance->data % n) + 1;
}

int main() {
    int n = 10;
    int randomNumber = generateRandomNumber(n);
    printf("Random Number between 1 and %d: %d\n", n, randomNumber);
    return 0;
}