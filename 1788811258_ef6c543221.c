#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static int *instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = 0;
    }
    return instance;
}

// Factory Method Pattern
typedef int (*FactoryMethod)();

typedef struct {
    FactoryMethod create;
} Factory;

Factory factory1 = { .create = getInstance };

// Factory Method Usage
int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    Factory* factory;
    if (choice == 0) {
        factory = &factory1;
    } else {
        // Assume another factory is created elsewhere
    }

    int* obj = factory->create();
    (*obj)++;
    printf("Object value: %d\n", *obj);

    free(obj);
    return 0;
}