#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Design Pattern
typedef struct {
    int number;
    int *data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = (int*)malloc(sizeof(int) * MAX_NUM);
        for (int i = 0; i < MAX_NUM; i++) {
            instance.data[i] = rand() % 1000;
        }
        instance.number = 0;
        initialized = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*generate)(int*);
} Strategy;

void generateRandom(int *data) {
    for (int i = 0; i < MAX_NUM; i++) {
        data[i] = rand() % 1000;
    }
}

void generateSorted(int *data) {
    for (int i = 0; i < MAX_NUM; i++) {
        data[i] = i * 10;
    }
}

Strategy strategies[] = {
    {generateRandom},
    {generateSorted}
};

// Factory Design Pattern
typedef struct {
    Strategy strategy;
} Factory;

Factory createFactory(int type) {
    Factory factory;
    factory.strategy = strategies[type];
    return factory;
}

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance();
    Factory factory = createFactory(rand() % 2);

    factory.strategy.generate(singleton->data);
    singleton->number = rand() % 100;

    printf("Generated number: %d\n", singleton->number);
    printf("Generated data: ");
    for (int i = 0; i < MAX_NUM; i++) {
        printf("%d ", singleton->data[i]);
    }
    printf("\n");

    free(singleton->data);
    return 0;
}