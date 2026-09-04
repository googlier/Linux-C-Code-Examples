#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
    }
    return instance;
}

void* FactoryCreateInstance(char* type) {
    if (strcmp(type, "Singleton") == 0) {
        return SingletonGetInstance();
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    char* type = rand() % 2 == 0 ? "Singleton" : "Other";

    void* instance = FactoryCreateInstance(type);

    if (instance != NULL) {
        printf("Instance created: %p\n", instance);
    } else {
        printf("Instance creation failed\n");
    }

    return 0;
}