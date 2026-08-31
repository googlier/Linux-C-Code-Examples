#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define GET_SINGLETON(type) ((type*)(((char*)malloc(sizeof(type))) + sizeof(type)))

typedef struct {
    int data;
} Singleton;

void* Singleton_init() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = GET_SINGLETON(Singleton);
        instance->data = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    Singleton *singleton = (Singleton*)Singleton_init();
    printf("Singleton Data: %d\n", singleton->data);
    return 0;
}