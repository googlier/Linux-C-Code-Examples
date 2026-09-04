#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* singleton_instance = NULL;

void* singleton_get_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = malloc(sizeof(int));
        * (int*)singleton_instance = rand() % 100;
    }
    return singleton_instance;
}

int main() {
    srand(time(NULL));
    void* instance1 = singleton_get_instance();
    void* instance2 = singleton_get_instance();

    if (instance1 == instance2) {
        printf("Same instance: %d\n", *(int*)instance1);
    } else {
        printf("Different instances\n");
    }

    free(singleton_instance);
    return 0;
}