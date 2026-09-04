#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* singletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
        if (instance == NULL) {
            fprintf(stderr, "Failed to allocate memory\n");
            exit(1);
        }
    }
    return instance;
}

int main() {
    srand(time(NULL));
    void* instance1 = singletonGetInstance();
    void* instance2 = singletonGetInstance();
    if (instance1 == instance2) {
        printf("Singleton pattern works correctly\n");
    } else {
        printf("Singleton pattern failed\n");
    }
    free(instance1);
    return 0;
}