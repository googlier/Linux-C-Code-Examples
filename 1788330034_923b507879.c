#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
        printf("Singleton instance created\n");
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    if (choice == 0) {
        printf("Creating Singleton instance\n");
        SingletonGetInstance();
    } else {
        printf("Attempting to create second Singleton instance\n");
        void* instance2 = SingletonGetInstance();
        if (instance2 == SingletonGetInstance()) {
            printf("Singleton pattern enforced\n");
        } else {
            printf("Singleton pattern violated\n");
        }
    }

    return 0;
}