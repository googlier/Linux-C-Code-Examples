#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if(instance == NULL) {
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    if(instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Strategy pattern
typedef struct Strategy {
    void (*execute)(struct Strategy*);
} Strategy;

void strategyA(struct Strategy *self) {
    printf("Executing Strategy A\n");
}

void strategyB(struct Strategy *self) {
    printf("Executing Strategy B\n");
}

int main() {
    srand(time(NULL));

    struct Singleton *singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    Strategy *strategy = (Strategy*) malloc(sizeof(Strategy));
    if(rand() % 2 == 0) {
        strategy->execute = strategyA;
    } else {
        strategy->execute = strategyB;
    }

    strategy->execute(strategy);

    freeInstance();
    free(strategy);

    return 0;
}