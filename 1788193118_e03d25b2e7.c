#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PROBLEMS 10
#define MAX_PROBLEM_LENGTH 100

// Singleton Design Pattern
typedef struct {
    int instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = 1;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    int type;
    void (*execute)();
} Factory;

void executeProblem1() {
    printf("Executing Problem 1\n");
}

void executeProblem2() {
    printf("Executing Problem 2\n");
}

Factory* createFactory(int type) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->type = type;
    if (type == 1) {
        factory->execute = executeProblem1;
    } else if (type == 2) {
        factory->execute = executeProblem2;
    }
    return factory;
}

int main() {
    srand(time(NULL));
    int problemType = rand() % 2 + 1;

    Factory* factory = createFactory(problemType);
    factory->execute();

    Singleton* instance = getInstance();
    printf("Singleton instance count: %d\n", instance->instance);

    free(factory);
    free(instance);

    return 0;
}