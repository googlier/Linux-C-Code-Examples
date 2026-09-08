#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(int));
        if (instance == NULL) {
            return NULL;
        }
        * (int*)instance = rand() % ARRAY_SIZE;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    void* instance1 = SingletonGetInstance();
    void* instance2 = SingletonGetInstance();
    if (instance1 != NULL && instance2 != NULL) {
        printf("Singleton instance value: %d\n", *(int*)instance1);
        printf("Both instances are the same: %s\n", (instance1 == instance2) ? "Yes" : "No");
    }
    return 0;
}