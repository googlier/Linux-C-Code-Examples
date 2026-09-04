#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int id;
    int value;
} Object;

typedef struct {
    Object objects[MAX_OBJECTS];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        srand(time(NULL));
        for (int i = 0; i < MAX_OBJECTS; i++) {
            instance.objects[i].id = i;
            instance.objects[i].value = rand() % 100;
        }
        instance.count = MAX_OBJECTS;
        initialized = 1;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*create)(void);
} Factory;

Factory* createFactory(int type) {
    static Factory factories[2] = {
        { .create = malloc }, // Factory for creating int pointers
        { .create = calloc }  // Factory for creating int arrays
    };
    return &factories[type];
}

int main() {
    Singleton* singleton = getInstance();
    for (int i = 0; i < singleton->count; i++) {
        printf("Object %d: ID=%d, Value=%d\n", i, singleton->objects[i].id, singleton->objects[i].value);
    }

    Factory* factory = createFactory(0); // Create factory for int pointers
    int* ptr = (int*)factory->create(sizeof(int));
    *ptr = 42;
    printf("Value from factory: %d\n", *ptr);
    free(ptr);

    factory = createFactory(1); // Create factory for int arrays
    int* array = (int*)factory->create(5 * sizeof(int));
    for (int i = 0; i < 5; i++) {
        array[i] = i * 10;
    }
    printf("Array from factory: ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
    free(array);

    return 0;
}