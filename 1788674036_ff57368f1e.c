#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
        if (instance != NULL) {
            printf("Singleton instance created\n");
        }
    }
    return instance;
}

int main() {
    srand(time(0));
    int* instance1 = SingletonGetInstance();
    int* instance2 = SingletonGetInstance();

    if (instance1 == instance2) {
        printf("Singleton works as expected\n");
    } else {
        printf("Singleton does not work as expected\n");
    }

    free(instance1);
    return 0;
}