#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* simpleFactory(const char* type) {
    if (type == NULL) return NULL;
    if (strcmp(type, "circle") == 0) {
        return malloc(sizeof(int));
    } else if (strcmp(type, "square") == 0) {
        return malloc(sizeof(int) * 2);
    }
    return NULL;
}

void* (*factoryFunction)(const char*);

void initializeFactory() {
    srand(time(NULL));
    int randomType = rand() % 2;
    if (randomType == 0) {
        factoryFunction = (void* (*)(const char*))simpleFactory;
    } else {
        factoryFunction = (void* (*)(const char*))simpleFactory;
    }
}

void* createShape(const char* type) {
    return factoryFunction(type);
}

int main() {
    initializeFactory();
    void* shape = createShape("circle");
    if (shape != NULL) {
        free(shape);
        printf("Circle created\n");
    } else {
        printf("Shape creation failed\n");
    }
    return 0;
}