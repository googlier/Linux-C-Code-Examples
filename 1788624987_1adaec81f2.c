#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* Singleton_GetInstance() {
    static int instance_created = 0;
    static int* instance = NULL;

    if (!instance_created) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
        instance_created = 1;
    }

    return instance;
}

int main() {
    srand(time(NULL));

    int* instance1 = (int*)Singleton_GetInstance();
    int* instance2 = (int*)Singleton_GetInstance();

    if (instance1 == instance2) {
        printf("Singleton pattern works: Both instances point to the same memory location.\n");
    } else {
        printf("Singleton pattern failed: Instances point to different memory locations.\n");
    }

    printf("Value of instance: %d\n", *instance1);

    free(instance1);
    return 0;
}