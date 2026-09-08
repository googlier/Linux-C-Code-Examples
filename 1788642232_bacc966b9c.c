#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct {
    int data;
    int count;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance[MAX_INSTANCES] = { NULL };
    int index = 0;
    while (index < MAX_INSTANCES && instance[index] != NULL) {
        index++;
    }
    if (index < MAX_INSTANCES) {
        instance[index] = (Singleton*)malloc(sizeof(Singleton));
        instance[index]->data = data;
        instance[index]->count = 1;
        return instance[index];
    }
    return NULL;
}

void incrementCount(Singleton* instance) {
    if (instance != NULL) {
        instance->count++;
    }
}

int main() {
    srand(time(NULL));

    int array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    Singleton* singleton = getInstance(array[0]);
    incrementCount(singleton);

    printf("Random Array: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    printf("Singleton Data: %d\n", singleton->data);
    printf("Singleton Count: %d\n", singleton->count);

    return 0;
}