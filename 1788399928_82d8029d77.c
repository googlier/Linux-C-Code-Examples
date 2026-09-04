#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 1000;
    }
    return instance;
}

// Factory Method Pattern
typedef struct {
    void (*create)(void);
} Factory;

void createSingletonInstance() {
    getInstance();
}

Factory factory = {createSingletonInstance};

int main() {
    srand(time(0));

    // Using Singleton Pattern
    struct Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Using Factory Method Pattern
    factory.create();

    // Random Array Manipulation
    int array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    int sum = 0;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        sum += array[i];
    }

    printf("Sum of Array Elements: %d\n", sum);

    return 0;
}