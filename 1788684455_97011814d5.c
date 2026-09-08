#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

void destroyInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Strategy Pattern
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Strategy strategies[] = { {add}, {subtract} };
int strategyCount = sizeof(strategies) / sizeof(strategies[0]);

int main() {
    srand(time(NULL));

    // Singleton Usage
    struct Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);
    destroyInstance();

    // Strategy Pattern Usage
    int a = rand() % 100;
    int b = rand() % 100;
    int choice = rand() % strategyCount;
    int result = strategies[choice].execute(a, b);
    printf("Strategy Result: %d\n", result);

    return 0;
}