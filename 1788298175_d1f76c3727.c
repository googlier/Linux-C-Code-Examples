#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
        // Simulate resource initialization
        * (int*)instance = rand();
    }
    return instance;
}

int main() {
    srand(time(NULL));
    void* instance1 = SingletonGetInstance();
    void* instance2 = SingletonGetInstance();
    if (instance1 == instance2) {
        printf("Singleton works correctly. Both instances are the same.\n");
        printf("Instance value: %d\n", *(int*)instance1);
    } else {
        printf("Singleton does not work correctly.\n");
    }
    free(instance1);
    return 0;
}