#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance(void (*createInstance)(void)) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = createInstance();
    }
    return instance;
}

void createMyInstance(void) {
    printf("Creating instance\n");
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    if (choice == 0) {
        SingletonGetInstance(createMyInstance);
        SingletonGetInstance(createMyInstance);
    } else {
        void* instance1 = SingletonGetInstance(createMyInstance);
        void* instance2 = SingletonGetInstance(createMyInstance);
        if (instance1 == instance2) {
            printf("Instance is the same\n");
        } else {
            printf("Instance is different\n");
        }
    }
    return 0;
}