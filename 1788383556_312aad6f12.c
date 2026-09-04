#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance(void) {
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
    srand(time(NULL));

    void* instance1 = SingletonGetInstance();
    void* instance2 = SingletonGetInstance();

    if (instance1 == instance2) {
        printf("Singleton pattern works\n");
    } else {
        printf("Singleton pattern failed\n");
    }

    free(instance1);
    free(instance2);

    return 0;
}