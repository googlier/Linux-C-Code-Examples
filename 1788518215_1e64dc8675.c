#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* singleton_instance = NULL;

void* singleton_get_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = malloc(sizeof(int));
        if (singleton_instance == NULL) {
            return NULL;
        }
        *(int*)singleton_instance = rand() % 100;
    }
    return singleton_instance;
}

int main() {
    srand(time(NULL));

    void* instance1 = singleton_get_instance();
    void* instance2 = singleton_get_instance();

    if (instance1 == instance2) {
        printf("Singleton instance is shared\n");
    } else {
        printf("Singleton instance is not shared\n");
    }

    if (*(int*)instance1 == *(int*)instance2) {
        printf("Singleton instance holds the same value\n");
    } else {
        printf("Singleton instance holds different values\n");
    }

    free(instance1);

    return 0;
}