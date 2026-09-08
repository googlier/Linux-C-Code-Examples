#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
    }
    return instance;
}

void FreeSingletonInstance(void* instance) {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    void* instance = SingletonGetInstance();
    printf("Instance address: %p\n", instance);

    if (choice == 0) {
        FreeSingletonInstance(instance);
        printf("Instance freed\n");
    } else {
        printf("Instance not freed\n");
    }

    return 0;
}