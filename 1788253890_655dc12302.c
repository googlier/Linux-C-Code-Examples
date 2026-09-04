#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* singletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
        *instance = singletonGetInstance;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    void* instance1 = singletonGetInstance();
    void* instance2 = singletonGetInstance();
    if (instance1 == instance2) {
        printf("Singleton works correctly.\n");
    } else {
        printf("Singleton does not work correctly.\n");
    }
    return 0;
}