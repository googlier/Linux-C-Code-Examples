#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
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

// Factory Pattern
typedef struct {
    void (*create)(int*);
} Factory;

void createRandomNumber(int *num) {
    *num = rand() % 100;
}

void createEvenNumber(int *num) {
    *num = (rand() % 50) * 2;
}

void createOddNumber(int *num) {
    *num = (rand() % 50) * 2 + 1;
}

void createNumber(int type, int *num) {
    Factory factory[] = {
        {createRandomNumber},
        {createEvenNumber},
        {createOddNumber}
    };
    factory[type].create(num);
}

int main() {
    srand(time(NULL));

    int num;
    int type = rand() % 3; // Randomly choose between 0, 1, or 2
    createNumber(type, &num);

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
    printf("Random number of type %d: %d\n", type, num);

    return 0;
}