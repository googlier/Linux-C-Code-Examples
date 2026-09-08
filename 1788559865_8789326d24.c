#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
static int* singleton_instance = NULL;

int* get_singleton_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = (int*)malloc(sizeof(int) * SIZE);
        if (singleton_instance == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        for (int i = 0; i < SIZE; i++) {
            singleton_instance[i] = rand() % 100;
        }
    }
    return singleton_instance;
}

// Factory Design Pattern
typedef int (*FactoryFunction)();

int create_object() {
    return rand() % 100;
}

FactoryFunction factory = create_object;

int main() {
    srand(time(NULL));

    int* instance = get_singleton_instance();

    printf("Singleton Instance: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", instance[i]);
    }
    printf("\n");

    int object = factory();
    printf("Object created by factory: %d\n", object);

    free(instance);

    return 0;
}