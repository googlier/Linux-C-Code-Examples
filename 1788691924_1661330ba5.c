#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = instance;
    }
    return instance;
}

// Problem: Generate a random number between 1 and 100 and print it only if it's a prime number
int isPrime(int num) {
    if (num <= 1) return 0;
    for (int i = 2; i * i <= num; i++) {
        if (num % i == 0) return 0;
    }
    return 1;
}

int main() {
    srand(time(0));
    int randomNumber = rand() % 100 + 1;
    Singleton* singleton = getInstance(randomNumber);
    if (isPrime(randomNumber)) {
        printf("Prime Number: %d\n", singleton->data);
    } else {
        printf("Not a Prime Number: %d\n", singleton->data);
    }
    return 0;
}