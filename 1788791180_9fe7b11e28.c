#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* Singleton_GetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(int));
        * (int*)instance = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    void* instance1 = Singleton_GetInstance();
    void* instance2 = Singleton_GetInstance();
    printf("Instance 1: %d\n", *(int*)instance1);
    printf("Instance 2: %d\n", *(int*)instance2);
    return 0;
}