#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SingletonClassName Singleton
#define SingletonInstanceName instance
#define SingletonCreate() SingletonInstanceName = SingletonCreateHelper()
#define SingletonGetInstance() SingletonInstanceName

typedef struct Singleton {
    int data;
} Singleton;

static Singleton* SingletonInstanceName = NULL;

Singleton* SingletonCreateHelper() {
    if (SingletonInstanceName == NULL) {
        SingletonInstanceName = (Singleton*)malloc(sizeof(Singleton));
        SingletonInstanceName->data = rand() % 100;
    }
    return SingletonInstanceName;
}

void SingletonDisplayData() {
    Singleton* instance = SingletonGetInstance();
    printf("Data: %d\n", instance->data);
}

int main() {
    srand(time(NULL));
    SingletonCreate();
    SingletonDisplayData();
    return 0;
}