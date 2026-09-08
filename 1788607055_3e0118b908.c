#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void* SingletonGetInstance(void) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int* data = (int*)SingletonGetInstance();
    *data = rand() % MAX;

    printf("Random Number: %d\n", *data);

    free(data);
    return 0;
}