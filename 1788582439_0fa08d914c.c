#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
    int *array;
    int size;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance[MAX_INSTANCE] = {NULL};
    if(instance[0] == NULL) {
        instance[0] = (Singleton*)malloc(sizeof(Singleton));
        instance[0]->data = data;
        instance[0]->size = rand() % 10 + 1;
        instance[0]->array = (int*)malloc(sizeof(int) * instance[0]->size);
        for(int i = 0; i < instance[0]->size; i++) {
            instance[0]->array[i] = rand() % 100;
        }
    }
    return instance[0];
}

int main() {
    srand(time(NULL));
    Singleton *singleton = getInstance(42);
    printf("Data: %d\n", singleton->data);
    printf("Array: ");
    for(int i = 0; i < singleton->size; i++) {
        printf("%d ", singleton->array[i]);
    }
    printf("\n");
    free(singleton->array);
    free(singleton);
    return 0;
}