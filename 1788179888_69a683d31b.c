#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton design pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % MAX_NUM;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Random number from Singleton: %d\n", singleton->value);
    free(singleton);
    return 0;
}