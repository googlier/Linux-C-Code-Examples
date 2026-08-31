#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* singletonGetInstance(void);
void singletonDestroyInstance(void);

typedef struct {
    int data;
} Singleton;

Singleton* instance = NULL;

void* singletonGetInstance(void) {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance != NULL) {
            instance->data = rand() % 100;
        }
    }
    return instance;
}

void singletonDestroyInstance(void) {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));
    void* instance1 = singletonGetInstance();
    void* instance2 = singletonGetInstance();

    if (instance1 == instance2) {
        printf("Same instance: %d\n", ((Singleton*)instance1)->data);
    } else {
        printf("Different instances\n");
    }

    singletonDestroyInstance();

    return 0;
}