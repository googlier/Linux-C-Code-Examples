#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(int));
        if (instance != NULL) {
            *(int*)instance = rand() % 100;
        }
    }
    return instance;
}

int main() {
    srand(time(NULL));
    void* instance1 = SingletonGetInstance();
    void* instance2 = SingletonGetInstance();
    if (instance1 == instance2) {
        printf("Singleton pattern is working: both instances are the same\n");
        printf("Value: %d\n", *(int*)instance1);
    } else {
        printf("Singleton pattern is not working\n");
    }
    free(instance1);
    return 0;
}