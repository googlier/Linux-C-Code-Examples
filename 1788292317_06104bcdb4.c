#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* singletonGetInstance(void (*constructor)(), void (*destructor)()) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = constructor();
    }
    return instance;
}

void destructor(void* instance) {
    free(instance);
}

void constructor() {
    printf("Singleton instance created\n");
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    if (choice == 0) {
        singletonGetInstance(constructor, destructor);
    } else {
        singletonGetInstance(constructor, destructor);
    }

    return 0;
}