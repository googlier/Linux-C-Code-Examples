#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance(void) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
        // Simulate resource initialization
        * (int**)instance = (int*)malloc(sizeof(int));
        **(int**)instance = 42;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int* singletonValue = (int*)SingletonGetInstance();
    printf("Singleton value: %d\n", *singletonValue);
    free(singletonValue);
    return 0;
}