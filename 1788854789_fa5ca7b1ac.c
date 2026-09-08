#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SINGLETON_INSTANCE if(instance == NULL) { instance = (struct Singleton*)malloc(sizeof(struct Singleton)); }
#define GET_SINGLETON_INSTANCE (struct Singleton*)SINGLETON_INSTANCE instance

struct Singleton {
    int data;
};

struct Singleton* instance = NULL;

struct Singleton* getSingletonInstance() {
    GET_SINGLETON_INSTANCE
    return instance;
}

void setSingletonData(int value) {
    GET_SINGLETON_INSTANCE
    instance->data = value;
}

int getSingletonData() {
    GET_SINGLETON_INSTANCE
    return instance->data;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    setSingletonData(randomValue);
    printf("Singleton Data: %d\n", getSingletonData());
    return 0;
}