#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void* Singleton_GetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(int));
        if (instance != NULL) {
            srand(time(NULL));
            int* value = (int*)instance;
            *value = rand() % MAX;
        }
    }
    return instance;
}

int main() {
    void* instance = Singleton_GetInstance();
    if (instance != NULL) {
        int* value = (int*)instance;
        printf("Random number: %d\n", *value);
    } else {
        printf("Failed to create instance\n");
    }
    return 0;
}