#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*generateRandomNumber)();
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.generateRandomNumber == NULL) {
        instance.data = 0;
        instance.generateRandomNumber = &generateRandomNumber;
    }
    return &instance;
}

int generateRandomNumber() {
    static int seed = 0;
    if (!seed) {
        seed = time(NULL);
        srand(seed);
    }
    return rand() % 100;
}

// Strategy Design Pattern
typedef struct {
    int (*execute)();
} Strategy;

void strategy1() {
    Singleton* instance = getInstance();
    instance->data = instance->generateRandomNumber();
    printf("Strategy 1: %d\n", instance->data);
}

void strategy2() {
    Singleton* instance = getInstance();
    instance->data = instance->generateRandomNumber();
    printf("Strategy 2: %d\n", instance->data * 2);
}

void strategy3() {
    Singleton* instance = getInstance();
    instance->data = instance->generateRandomNumber();
    printf("Strategy 3: %d\n", instance->data + 50);
}

Strategy strategies[3] = { {strategy1}, {strategy2}, {strategy3} };

int main() {
    int choice;
    printf("Choose a strategy (1, 2, 3): ");
    scanf("%d", &choice);
    if (choice >= 1 && choice <= 3) {
        strategies[choice - 1].execute();
    } else {
        printf("Invalid choice\n");
    }
    return 0;
}