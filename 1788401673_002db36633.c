#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void* SingletonGetInstance();

typedef struct {
    int value;
} Data;

typedef struct Singleton* SingletonPtr;

typedef struct Singleton {
    Data* data;
    SingletonPtr instance;
} Singleton;

SingletonPtr instance = NULL;

SingletonPtr SingletonGetInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = (Data*)malloc(sizeof(Data));
        instance->data->value = rand() % MAX;
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(0));
    SingletonPtr singleton = SingletonGetInstance();
    printf("Random Value: %d\n", singleton->data->value);
    return 0;
}