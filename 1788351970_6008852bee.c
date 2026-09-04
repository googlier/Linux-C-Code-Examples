#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*addData)(struct Singleton*, int);
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->addData = &addData;
    }
    return instance;
}

int addData(Singleton* self, int value) {
    self->data += value;
    return self->data;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    int randomValue = rand() % 100;
    int result = singleton->addData(singleton, randomValue);
    printf("Random Value: %d\n", randomValue);
    printf("Result: %d\n", result);
    free(singleton);
    return 0;
}