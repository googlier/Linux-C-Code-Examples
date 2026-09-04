#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
int instance_count = 0;

int* getInstance() {
    static int instance;
    if (instance_count < MAX_INSTANCES) {
        instance_count++;
        return &instance;
    }
    return NULL;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)();
} Strategy;

void strategy1() {
    printf("Executing Strategy 1\n");
}

void strategy2() {
    printf("Executing Strategy 2\n");
}

Strategy* createStrategy(int type) {
    if (type == 1) {
        Strategy* s = malloc(sizeof(Strategy));
        s->execute = strategy1;
        return s;
    } else if (type == 2) {
        Strategy* s = malloc(sizeof(Strategy));
        s->execute = strategy2;
        return s;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    int* instance = getInstance();
    if (instance == NULL) {
        printf("Singleton instance already exists\n");
    } else {
        printf("Singleton instance created\n");
    }

    // Strategy Pattern Usage
    int type = rand() % 2 + 1;
    Strategy* strategy = createStrategy(type);
    if (strategy != NULL) {
        strategy->execute();
        free(strategy);
    } else {
        printf("Invalid strategy type\n");
    }

    return 0;
}