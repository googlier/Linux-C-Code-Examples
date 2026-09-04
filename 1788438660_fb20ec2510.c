#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(int));
        * (int*)instance = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    void* instance = SingletonGetInstance();
    printf("Singleton instance value: %d\n", *(int*)instance);
    return 0;
}