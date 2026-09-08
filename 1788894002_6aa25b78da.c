#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(int));
        * (int*) instance = 42;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    void* instance1 = SingletonGetInstance();
    void* instance2 = SingletonGetInstance();
    
    if (instance1 == instance2) {
        printf("Singleton pattern works correctly!\n");
        printf("Value in instance: %d\n", *(int*) instance1);
    } else {
        printf("Singleton pattern failed!\n");
    }
    
    free(instance1);
    return 0;
}