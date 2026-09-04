#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE_MAX 10

typedef struct {
    int value;
} Singleton;

static Singleton instances[INSTANCE_MAX];
static int count = 0;

Singleton* getSingleton() {
    if (count < INSTANCE_MAX) {
        instances[count].value = rand() % 100;
        return &instances[count++];
    }
    return NULL;
}

void printSingletons() {
    for (int i = 0; i < count; i++) {
        printf("Singleton %d: %d\n", i, instances[i].value);
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 15; i++) {
        Singleton* singleton = getSingleton();
        if (singleton != NULL) {
            printf("Got Singleton: %d\n", singleton->value);
        } else {
            printf("No more instances available.\n");
            break;
        }
    }

    printSingletons();

    return 0;
}