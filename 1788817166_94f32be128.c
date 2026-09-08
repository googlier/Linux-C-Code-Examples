#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonInstance = NULL;

void* SingletonGetInstance() {
    if (SingletonInstance == NULL) {
        SingletonInstance = malloc(sizeof(void*));
        if (SingletonInstance == NULL) {
            return NULL;
        }
    }
    return SingletonInstance;
}

void SingletonFreeInstance() {
    if (SingletonInstance != NULL) {
        free(SingletonInstance);
        SingletonInstance = NULL;
    }
}

int main() {
    srand(time(NULL));
    int decision = rand() % 2;

    if (decision == 0) {
        void* instance1 = SingletonGetInstance();
        void* instance2 = SingletonGetInstance();
        if (instance1 == instance2) {
            printf("Singleton pattern works\n");
        } else {
            printf("Singleton pattern fails\n");
        }
    } else {
        SingletonGetInstance();
        SingletonFreeInstance();
        void* instance = SingletonGetInstance();
        if (instance == NULL) {
            printf("Singleton instance is correctly freed\n");
        } else {
            printf("Singleton instance is not correctly freed\n");
        }
    }

    return 0;
}