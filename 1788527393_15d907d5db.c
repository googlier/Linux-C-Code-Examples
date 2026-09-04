#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance[MAX_INSTANCES] = {NULL};
    static int created = 0;

    if(created == 0) {
        instance[0] = (Singleton*)malloc(sizeof(Singleton));
        instance[0]->value = rand() % 100;
        created = 1;
    }

    return instance[0];
}

void destroyInstance() {
    static int destroyed = 0;

    if(created == 1 && destroyed == 0) {
        free(getInstance());
        destroyed = 1;
    }
}

int main() {
    srand(time(NULL));

    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);

    destroyInstance();

    return 0;
}