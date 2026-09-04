#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* singletonInstance = NULL;

void* getInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = malloc(sizeof(int));
        * (int*)singletonInstance = rand() % 100;
    }
    return singletonInstance;
}

void* factoryMethod(char* type) {
    if (strcmp(type, "Singleton") == 0) {
        return getInstance();
    }
    return NULL;
}

void* createRandomObject() {
    char* types[] = {"Singleton", "Factory", "Observer", "Strategy", "Adapter"};
    srand(time(NULL));
    int randomIndex = rand() % 5;
    return factoryMethod(types[randomIndex]);
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        void* obj = createRandomObject();
        if (obj != NULL) {
            printf("Object %d: %d\n", i, *(int*)obj);
        } else {
            printf("Object %d: NULL\n", i);
        }
    }
    return 0;
}