#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

static struct Singleton *instance[MAX_INSTANCES] = {NULL};

struct Singleton {
    int data;
};

struct Singleton* getInstance(int id) {
    if (id >= MAX_INSTANCES || id < 0) {
        return NULL;
    }
    if (instance[id] == NULL) {
        instance[id] = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance[id]->data = rand() % 100;
    }
    return instance[id];
}

void freeInstance(int id) {
    if (id >= MAX_INSTANCES || id < 0) {
        return;
    }
    if (instance[id] != NULL) {
        free(instance[id]);
        instance[id] = NULL;
    }
}

int main() {
    srand(time(0));
    struct Singleton *s1 = getInstance(0);
    printf("Singleton Data: %d\n", s1->data);
    freeInstance(0);
    struct Singleton *s2 = getInstance(0);
    printf("Singleton Data (Same Instance): %d\n", s2->data);
    return 0;
}