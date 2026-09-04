#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* singletonGetInstance(void) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(int));
        * (int*) instance = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));

    void* instance1 = singletonGetInstance();
    void* instance2 = singletonGetInstance();

    if (instance1 == instance2) {
        printf("Same instance\n");
        printf("Value: %d\n", *(int*) instance1);
    } else {
        printf("Different instances\n");
    }

    return 0;
}