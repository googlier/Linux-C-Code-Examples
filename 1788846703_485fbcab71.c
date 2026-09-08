#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* singleton_instance = NULL;

void* singleton_get_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = malloc(sizeof(int));
        if (singleton_instance != NULL) {
            * (int*)singleton_instance = rand() % 100;
        }
    }
    return singleton_instance;
}

int main() {
    srand(time(NULL));

    void* instance1 = singleton_get_instance();
    void* instance2 = singleton_get_instance();

    if (instance1 == instance2) {
        printf("Singleton instance is working correctly. Value: %d\n", *(int*)instance1);
    } else {
        printf("Singleton pattern is not working correctly.\n");
    }

    free(instance1);
    free(instance2);

    return 0;
}