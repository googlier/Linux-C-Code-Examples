#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = 0;
    }
    return instance;
}

// Problem: Generate a random number between 1 and 100 and ensure it is a prime number using Singleton

int isPrime(int num) {
    if (num <= 1) return 0;
    for (int i = 2; i * i <= num; i++) {
        if (num % i == 0) return 0;
    }
    return 1;
}

int main() {
    srand(time(0));
    struct Singleton* singleton = getInstance();
    int num;
    do {
        num = rand() % 100 + 1;
    } while (!isPrime(num));
    singleton->data = num;
    printf("Prime number generated: %d\n", singleton->data);
    free(singleton);
    return 0;
}