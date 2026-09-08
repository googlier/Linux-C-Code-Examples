#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*fetchData)(void);
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 42;
        instance->fetchData = fetchData;
    }
    return instance;
}

int fetchData(void) {
    return getInstance()->data;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    Singleton* singleton = getInstance();
    singleton->data = randomValue;

    printf("Random Value: %d\n", singleton->fetchData());

    free(singleton);
    return 0;
}