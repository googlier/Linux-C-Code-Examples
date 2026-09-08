#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
    int count;
} Singleton;

static Singleton* instance[MAX_INSTANCE] = { NULL };

Singleton* getSingletonInstance() {
    if (instance[0] == NULL) {
        instance[0] = (Singleton*)malloc(sizeof(Singleton));
        if (instance[0] == NULL) {
            return NULL;
        }
        instance[0]->value = 0;
        instance[0]->count = 0;
    }
    return instance[0];
}

void setSingletonValue(int value) {
    Singleton* singleton = getSingletonInstance();
    if (singleton != NULL) {
        singleton->value = value;
        singleton->count++;
    }
}

int getSingletonValue() {
    Singleton* singleton = getSingletonInstance();
    if (singleton != NULL) {
        return singleton->value;
    }
    return -1;
}

void destroySingletonInstance() {
    if (instance[0] != NULL) {
        free(instance[0]);
        instance[0] = NULL;
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        setSingletonValue(rand() % 100);
        printf("Singleton value: %d\n", getSingletonValue());
    }

    destroySingletonInstance();

    return 0;
}