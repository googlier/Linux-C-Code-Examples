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
    srand(time(NULL));
    int* instance1 = SingletonGetInstance();
    int* instance2 = SingletonGetInstance();

    if (instance1 == instance2) {
        printf("Singleton instance is working correctly\n");
    } else {
        printf("Singleton instance is not working correctly\n");
    }

    free(instance1);
    return 0;
}