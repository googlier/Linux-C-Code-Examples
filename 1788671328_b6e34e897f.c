#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
    }
    return instance;
}

int main() {
    srand(time(0));
    void* instance1 = SingletonGetInstance();
    void* instance2 = SingletonGetInstance();

    if (instance1 == instance2) {
        printf("Singleton works correctly\n");
    } else {
        printf("Singleton does not work correctly\n");
    }

    free(instance1);
    free(instance2);
    return 0;
}