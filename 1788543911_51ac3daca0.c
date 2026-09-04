#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*create)()()(int);
} Factory;

int createOdd() {
    return 1 + (rand() % 50) * 2;
}

int createEven() {
    return rand() % 50 * 2;
}

Factory oddFactory = {createOdd};
Factory evenFactory = {createEven};

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void printOdd(int number) {
    if (number % 2 != 0) {
        printf("%d is odd\n", number);
    }
}

void printEven(int number) {
    if (number % 2 == 0) {
        printf("%d is even\n", number);
    }
}

Strategy oddStrategy = {printOdd};
Strategy evenStrategy = {printEven};

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    Factory* factory = rand() % 2 ? &oddFactory : &evenFactory;
    int number = factory->create()();

    Strategy* strategy = rand() % 2 ? &oddStrategy : &evenStrategy;
    strategy->execute(number);

    int array[SIZE];
    for (int i = 0; i < SIZE; i++) {
        array[i] = factory->create()();
    }

    for (int i = 0; i < SIZE; i++) {
        strategy->execute(array[i]);
    }

    return 0;
}