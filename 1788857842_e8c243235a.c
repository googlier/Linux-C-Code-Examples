#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Factory Pattern
typedef struct {
    void (*create)(int*);
} Factory;

void createCircle(int* data) {
    *data = 1;
}

void createSquare(int* data) {
    *data = 2;
}

Factory* getFactory(char* shape) {
    if (strcmp(shape, "circle") == 0) {
        static Factory factory = {createCircle};
        return &factory;
    } else if (strcmp(shape, "square") == 0) {
        static Factory factory = {createSquare};
        return &factory;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(NULL));

    Singleton* instance = getInstance();
    printf("Singleton Data: %d\n", instance->data);

    Factory* factory = getFactory("circle");
    int shapeData;
    factory->create(&shapeData);
    printf("Factory Circle Data: %d\n", shapeData);

    factory = getFactory("square");
    factory->create(&shapeData);
    printf("Factory Square Data: %d\n", shapeData);

    return 0;
}