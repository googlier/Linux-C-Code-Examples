#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)(int*);
} Factory;

void createOddNumber(int* number) {
    *number = (rand() % 100) * 2 + 1;
}

void createEvenNumber(int* number) {
    *number = (rand() % 100) * 2;
}

void* createNumber(char type) {
    if (type == 'O') {
        return createOddNumber;
    } else if (type == 'E') {
        return createEvenNumber;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(0));

    // Use Singleton to get a random value
    Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    // Use Factory to create a random number
    Factory* factory = (Factory*)createNumber(rand() % 2 == 0 ? 'E' : 'O');
    if (factory) {
        int number;
        factory->create(&number);
        printf("Random Number: %d\n", number);
    } else {
        printf("Invalid type\n");
    }

    return 0;
}