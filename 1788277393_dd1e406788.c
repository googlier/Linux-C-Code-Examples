#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

static struct Singleton {
    int value;
} *instance = NULL;
static int count = 0;

struct Singleton* getInstance(int value) {
    if (count < MAX_INSTANCE) {
        if (instance == NULL) {
            instance = (struct Singleton*)malloc(sizeof(struct Singleton));
            if (instance == NULL) {
                fprintf(stderr, "Memory allocation failed\n");
                exit(1);
            }
            instance->value = value;
            count++;
        }
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        count = 0;
    }
}

int main() {
    srand(time(NULL));
    int value = rand() % 100;
    struct Singleton* s = getInstance(value);
    printf("Singleton value: %d\n", s->value);
    freeInstance();
    return 0;
}