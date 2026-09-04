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

void SingletonSetInstance(void* newInstance) {
    static void* instance = NULL;
    instance = newInstance;
}

void* SingletonDestroyInstance() {
    static void* instance = NULL;
    void* temp = instance;
    instance = NULL;
    free(temp);
    return temp;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 3;

    if (choice == 0) {
        void* instance = SingletonGetInstance();
        printf("Instance: %p\n", instance);
    } else if (choice == 1) {
        void* newInstance = malloc(sizeof(void*));
        SingletonSetInstance(newInstance);
        printf("New Instance: %p\n", SingletonGetInstance());
    } else {
        void* instance = SingletonGetInstance();
        printf("Before Destroy: %p\n", instance);
        instance = SingletonDestroyInstance();
        printf("After Destroy: %p\n", instance);
    }

    return 0;
}