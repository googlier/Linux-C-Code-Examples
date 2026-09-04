#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

void* SingletonGetInstance() {
    static int* instance = NULL;
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % MAX_NUM;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int* instance1 = (int*)SingletonGetInstance();
    int* instance2 = (int*)SingletonGetInstance();

    if (instance1 == instance2) {
        printf("Singleton works: %d\n", *instance1);
    } else {
        printf("Singleton failed\n");
    }

    free(instance1);
    return 0;
}