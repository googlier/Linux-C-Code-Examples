```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
static struct Singleton {
    int data;
    struct Singleton *instance;
} *singletonInstance = NULL;

struct Singleton* getInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = (struct Singleton*) malloc(sizeof(struct Singleton));
        singletonInstance->data = rand() % 100;
        singletonInstance->instance = singletonInstance;
    }
    return singletonInstance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int*);
} Strategy;

void strategy1(int* data) {
    for (int i = 0; i < SIZE; i++) {
        data[i] *= 2;
    }
}

void strategy2(int* data) {
    for (int i = 0; i < SIZE; i++) {
        data[i] += 10;
    }
}

void strategy3(int* data) {
    for (int i = 0; i < SIZE; i++) {
        data[i] -= 5;
    }
}

Strategy strategies[] = {strategy1, strategy2, strategy3};

int main() {
    srand(time(NULL));

    int data[SIZE];
    for (int i = 0; i < SIZE; i++) {
        data[i] = rand() % 100;
    }

    struct Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    int strategyIndex = rand() % 3;
    strategies[strategyIndex](data);

    printf("Modified data:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    return 0;
}
```