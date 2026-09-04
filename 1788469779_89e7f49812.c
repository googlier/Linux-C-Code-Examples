#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void* Singleton(void* arg) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
        // Simulate initialization
        *instance = arg;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int random_number = rand() % MAX;
    void* singleton_instance = Singleton(&random_number);
    printf("Singleton instance value: %d\n", *(int*)singleton_instance);
    return 0;
}