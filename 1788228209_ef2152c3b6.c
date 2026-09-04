#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
        *instance = (void*)123;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 3;
    void* instance = SingletonGetInstance();

    if (choice == 0) {
        printf("Instance: %p\n", instance);
    } else if (choice == 1) {
        printf("Instance: %p\n", instance);
    } else {
        printf("Instance: %p\n", instance);
    }

    return 0;
}