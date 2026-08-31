#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// SingletonInstance
static void* SingletonInstance = NULL;

// CreateInstance
void* CreateInstance() {
    if (SingletonInstance == NULL) {
        SingletonInstance = malloc(sizeof(int));
        * (int*)SingletonInstance = rand() % 100;
    }
    return SingletonInstance;
}

// DeleteInstance
void DeleteInstance() {
    if (SingletonInstance != NULL) {
        free(SingletonInstance);
        SingletonInstance = NULL;
    }
}

// SingletonGet
int SingletonGet() {
    return *(int*)SingletonInstance;
}

// End Singleton Design Pattern

int main() {
    srand(time(NULL));
    CreateInstance();
    printf("Singleton Value: %d\n", SingletonGet());
    DeleteInstance();
    return 0;
}