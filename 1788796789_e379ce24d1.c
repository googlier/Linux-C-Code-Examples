#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* FactoryMethod(int type) {
    if (type == 0) {
        return malloc(sizeof(int));
    } else if (type == 1) {
        return malloc(sizeof(float));
    } else {
        return NULL;
    }
}

void* SingletonInstance = NULL;

void* SingletonFactory(int type) {
    if (SingletonInstance == NULL) {
        SingletonInstance = FactoryMethod(type);
    }
    return SingletonInstance;
}

int main() {
    srand(time(NULL));

    int type = rand() % 2;

    void* instance = SingletonFactory(type);
    if (instance != NULL) {
        printf("Singleton instance created successfully\n");
        free(instance);
    } else {
        printf("Failed to create singleton instance\n");
    }

    return 0;
}