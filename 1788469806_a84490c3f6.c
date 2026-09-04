#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonInstance = NULL;

void* SingletonGetInstance() {
    if (SingletonInstance == NULL) {
        SingletonInstance = malloc(sizeof(int));
        * (int*)SingletonInstance = rand() % 100;
    }
    return SingletonInstance;
}

int main() {
    srand(time(NULL));
    void* instance1 = SingletonGetInstance();
    void* instance2 = SingletonGetInstance();
    printf("Singleton instance value: %d\n", *(int*)instance1);
    if (instance1 == instance2) {
        printf("Singleton works correctly\n");
    } else {
        printf("Singleton failed\n");
    }
    free(instance1);
    return 0;
}