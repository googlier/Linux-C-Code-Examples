#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SINGLETON_INSTANCE(Type) static Type* instance = NULL;

#define GET_INSTANCE(Type) \
    if (instance == NULL) { \
        instance = (Type*)malloc(sizeof(Type)); \
        if (instance == NULL) { \
            fprintf(stderr, "Memory allocation failed\n"); \
            exit(1); \
        } \
    } \
    return instance;

#define RELEASE_INSTANCE(Type) \
    if (instance != NULL) { \
        free(instance); \
        instance = NULL; \
    }

typedef struct {
    SINGLETON_INSTANCE(MySingleton)
    int data;
} MySingleton;

void* CreateMySingleton() {
    GET_INSTANCE(MySingleton)
}

void ReleaseMySingleton() {
    RELEASE_INSTANCE(MySingleton)
}

void SetData(int value) {
    MySingleton* instance = (MySingleton*)CreateMySingleton();
    instance->data = value;
}

int GetData() {
    MySingleton* instance = (MySingleton*)CreateMySingleton();
    return instance->data;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    SetData(randomValue);
    printf("Random Value: %d\n", GetData());
    ReleaseMySingleton();
    return 0;
}