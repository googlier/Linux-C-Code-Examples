#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance(void);
void SingletonDestroyInstance(void);
void SingletonDoSomething(void);

typedef struct {
    int data;
} SingletonData;

static SingletonData* singletonInstance = NULL;

void* SingletonGetInstance(void) {
    if (singletonInstance == NULL) {
        singletonInstance = (SingletonData*)malloc(sizeof(SingletonData));
        if (singletonInstance != NULL) {
            singletonInstance->data = rand();
        }
    }
    return (void*)singletonInstance;
}

void SingletonDestroyInstance(void) {
    if (singletonInstance != NULL) {
        free(singletonInstance);
        singletonInstance = NULL;
    }
}

void SingletonDoSomething(void) {
    if (singletonInstance != NULL) {
        printf("Singleton data: %d\n", singletonInstance->data);
    }
}

int main() {
    srand(time(NULL));
    SingletonGetInstance();
    SingletonDoSomething();
    SingletonDestroyInstance();
    return 0;
}