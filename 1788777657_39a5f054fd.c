#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if(instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Problem: Generate a random number between 1 and 100 and ensure it's a prime number
int isPrime(int num) {
    if(num <= 1) return 0;
    if(num <= 3) return 1;
    if(num % 2 == 0 || num % 3 == 0) return 0;
    for(int i = 5; i * i <= num; i += 6) {
        if(num % i == 0 || num % (i + 2) == 0) return 0;
    }
    return 1;
}

int generatePrime() {
    int num;
    do {
        num = rand() % 100 + 1;
    } while(!isPrime(num));
    return num;
}

int main() {
    srand(time(NULL));
    int primeNumber = getInstance(generatePrime())->data;
    printf("Generated Prime Number: %d\n", primeNumber);
    return 0;
}