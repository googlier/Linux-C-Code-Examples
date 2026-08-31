#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int id;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance[MAX_INSTANCES];
    static int count = 0;

    if (count < MAX_INSTANCES) {
        instance[count++] = (Singleton*)malloc(sizeof(Singleton));
        instance[count-1]->id = rand() % 100;
    }

    return instance[0];
}

void destroyInstance(Singleton* instance) {
    if (instance) {
        free(instance);
    }
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton ID: %d\n", singleton->id);
    destroyInstance(singleton);
    return 0;
}