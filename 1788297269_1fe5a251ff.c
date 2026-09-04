#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_INSTANCES 1

typedef struct {
    int id;
    int value;
} Singleton;

static Singleton *instance[MAX_INSTANCES] = {NULL};

Singleton* getInstance(int id) {
    if (id < 0 || id >= MAX_INSTANCES) {
        return NULL;
    }
    if (instance[id] == NULL) {
        instance[id] = (Singleton*)malloc(sizeof(Singleton));
        instance[id]->id = id;
        instance[id]->value = rand() % 100;
    }
    return instance[id];
}

void freeInstance(int id) {
    if (id >= 0 && id < MAX_INSTANCES && instance[id] != NULL) {
        free(instance[id]);
        instance[id] = NULL;
    }
}

int main() {
    srand(time(NULL));
    Singleton *s1 = getInstance(0);
    Singleton *s2 = getInstance(0);
    Singleton *s3 = getInstance(1);

    printf("s1 value: %d\n", s1->value);
    printf("s2 value: %d\n", s2->value);
    printf("s3 value: %d\n", s3->value);

    freeInstance(0);
    freeInstance(1);

    return 0;
}