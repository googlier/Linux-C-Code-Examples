#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        if (instance != NULL) {
            *instance = rand();
        }
    }
    return instance;
}

int main() {
    srand(time(0));

    int* value = getInstance();
    printf("Singleton instance value: %d\n", *value);

    int* value2 = getInstance();
    printf("Singleton instance value: %d\n", *value2);

    if (value == value2) {
        printf("Both pointers point to the same instance\n");
    } else {
        printf("Pointers point to different instances\n");
    }

    free(instance);
    return 0;
}