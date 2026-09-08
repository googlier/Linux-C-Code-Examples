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

void SingletonFreeInstance(void* instance) {
    free(instance);
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    if (choice == 0) {
        void* instance = SingletonGetInstance();
        printf("Singleton instance created at: %p\n", instance);
    } else {
        void* instance = SingletonGetInstance();
        printf("Singleton instance already exists at: %p\n", instance);
        SingletonFreeInstance(instance);
        printf("Singleton instance freed\n");
    }

    return 0;
}