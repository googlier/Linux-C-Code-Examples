#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonClassName Singleton
#define SingletonClassNameImpl SingletonImpl

typedef struct SingletonClassNameImpl {
    int value;
} SingletonClassName;

SingletonClassName* SingletonClassNameGet() {
    static SingletonClassName* instance = NULL;
    if (instance == NULL) {
        instance = (SingletonClassName*)malloc(sizeof(SingletonClassName));
        instance->value = rand() % 100;
    }
    return instance;
}

void SingletonClassNameDestroy() {
    SingletonClassName* instance = SingletonClassNameGet();
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));

    SingletonClassName* singleton = SingletonClassNameGet();
    printf("Singleton value: %d\n", singleton->value);

    SingletonClassNameDestroy();

    return 0;
}