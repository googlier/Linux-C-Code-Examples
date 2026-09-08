#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* SingletonInstance = NULL;

void* GetSingletonInstance() {
    if (SingletonInstance == NULL) {
        SingletonInstance = malloc(sizeof(int));
        * (int*)SingletonInstance = rand() % 100;
    }
    return SingletonInstance;
}

int main() {
    srand(time(0));
    int* instance = (int*)GetSingletonInstance();
    printf("Singleton instance value: %d\n", *instance);
    return 0;
}