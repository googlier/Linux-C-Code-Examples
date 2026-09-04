#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* Singleton(void* arg) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = arg;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int* sharedResource = (int*)malloc(sizeof(int));
    *sharedResource = rand() % 100;

    void* instance1 = Singleton(sharedResource);
    void* instance2 = Singleton(sharedResource);

    if (instance1 == instance2) {
        printf("Both instances point to the same memory address.\n");
    } else {
        printf("Different instances point to different memory addresses.\n");
    }

    free(sharedResource);
    return 0;
}