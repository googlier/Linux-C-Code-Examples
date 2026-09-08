#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
        srand(time(NULL));
        * (int*)instance = rand() % MAX_NUM;
    }
    return instance;
}

int main() {
    int* instance1 = (int*)SingletonGetInstance();
    int* instance2 = (int*)SingletonGetInstance();

    if (instance1 == instance2) {
        printf("Singleton pattern is working. Both instances point to the same memory location.\n");
        printf("Value: %d\n", *instance1);
    } else {
        printf("Singleton pattern is not working. Instances point to different memory locations.\n");
    }

    free(instance1);
    free(instance2);

    return 0;
}