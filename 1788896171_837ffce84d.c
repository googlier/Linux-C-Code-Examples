#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Data;

typedef struct {
    Data data;
} Singleton;

Singleton* getSingleton() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance != NULL) {
            instance->data.value = rand() % 100;
        }
    }
    return instance;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getSingleton();
    printf("Singleton value: %d\n", singleton->data.value);
    return 0;
}