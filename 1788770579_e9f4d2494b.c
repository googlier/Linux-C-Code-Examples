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

void SingletonSetInstance(void* instance) {
    static void* instance_ptr = NULL;
    instance_ptr = instance;
}

int main() {
    srand(time(0));
    int pattern = rand() % 2;

    if (pattern == 0) {
        printf("Singleton Pattern\n");
        void* instance1 = SingletonGetInstance();
        void* instance2 = SingletonGetInstance();

        if (instance1 == instance2) {
            printf("Single instance\n");
        } else {
            printf("Multiple instances\n");
        }
    } else {
        printf("Factory Pattern\n");
        void* instance1 = SingletonGetInstance();
        void* instance2 = SingletonGetInstance();

        if (instance1 == instance2) {
            printf("Single instance\n");
        } else {
            printf("Multiple instances\n");
        }
    }

    return 0;
}