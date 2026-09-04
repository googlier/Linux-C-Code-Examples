#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void* SingletonInstance = NULL;

void* SingletonCreate() {
    if (SingletonInstance == NULL) {
        SingletonInstance = malloc(sizeof(int));
        * (int*)SingletonInstance = rand() % MAX;
    }
    return SingletonInstance;
}

int SingletonGetValue() {
    if (SingletonInstance != NULL) {
        return *(int*)SingletonInstance;
    }
    return -1;
}

int main() {
    srand(time(NULL));
    printf("Singleton Value: %d\n", SingletonGetValue());
    printf("Singleton Value: %d\n", SingletonGetValue());
    return 0;
}