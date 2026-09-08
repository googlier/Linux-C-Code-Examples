#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    
    int* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", *singletonInstance);
    
    int* anotherInstance = getInstance();
    printf("Another Instance Value: %d\n", *anotherInstance);
    
    if (singletonInstance == anotherInstance) {
        printf("Both instances are the same.\n");
    } else {
        printf("Both instances are different.\n");
    }
    
    free(singletonInstance);
    return 0;
}