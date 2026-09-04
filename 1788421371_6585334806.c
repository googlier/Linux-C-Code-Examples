#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Pattern Implementation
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
    srand(time(0));
    Singleton* singleton = getInstance();
    printf("Random Number: %d\n", singleton->value);
    return 0;
}