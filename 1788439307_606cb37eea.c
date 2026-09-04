#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
        if (instance != NULL) {
            printf("Instance created\n");
        }
    }
    return instance;
}

int main() {
    srand(time(0));
    int choice = rand() % 2;

    if (choice == 0) {
        printf("Using Singleton pattern\n");
        void* instance = SingletonGetInstance();
        printf("Instance address: %p\n", instance);
    } else {
        printf("Using Factory pattern\n");
        void* instance = malloc(sizeof(void*));
        if (instance != NULL) {
            printf("Instance created\n");
            printf("Instance address: %p\n", instance);
            free(instance);
        }
    }

    return 0;
}