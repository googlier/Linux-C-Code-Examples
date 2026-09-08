#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance(void (*creator)()) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = creator();
    }
    return instance;
}

void* CreateSingletonInstance() {
    static int count = 0;
    if (count == 0) {
        printf("Creating Singleton Instance\n");
        count++;
    } else {
        printf("Using Existing Singleton Instance\n");
    }
    return (void*)malloc(sizeof(int));
}

void PrintMessage(void* instance) {
    printf("Message from Singleton: %p\n", instance);
}

int main() {
    srand(time(NULL));
    void* instance = SingletonGetInstance(CreateSingletonInstance);
    PrintMessage(instance);
    return 0;
}