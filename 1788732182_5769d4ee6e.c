#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance(int newData) {
    static Singleton* instance[MAX_INSTANCE];
    static int initialized = 0;

    if (!initialized) {
        initialized = 1;
        for (int i = 0; i < MAX_INSTANCE; i++) {
            instance[i] = NULL;
        }
    }

    if (instance[0] == NULL) {
        instance[0] = (Singleton*)malloc(sizeof(Singleton));
        instance[0]->data = newData;
    }

    return instance[0];
}

int main() {
    srand(time(NULL));

    int randomData = rand() % 100;

    Singleton* singleton = getInstance(randomData);

    printf("Singleton Data: %d\n", singleton->data);

    return 0;
}