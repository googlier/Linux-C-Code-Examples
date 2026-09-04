#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int value;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance != NULL) {
            instance->value = rand() % MAX_NUM;
        }
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));
    struct Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
    freeInstance();
    return 0;
}