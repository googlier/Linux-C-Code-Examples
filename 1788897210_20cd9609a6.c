#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* factory_method(const char* type) {
    if (type == NULL) return NULL;
    if (strcmp(type, "A") == 0) {
        return (void*)malloc(sizeof(int));
    } else if (strcmp(type, "B") == 0) {
        return (void*)malloc(sizeof(float));
    } else {
        return NULL;
    }
}

void* singleton_instance = NULL;

void* singleton(const char* type) {
    if (singleton_instance == NULL) {
        singleton_instance = factory_method(type);
    }
    return singleton_instance;
}

int main() {
    srand(time(NULL));
    const char* types[] = {"A", "B"};
    int choice = rand() % 2;
    void* instance = singleton(types[choice]);

    if (instance != NULL) {
        if (choice == 0) {
            int* int_instance = (int*)instance;
            *int_instance = 42;
            printf("Int Singleton Instance: %d\n", *int_instance);
        } else if (choice == 1) {
            float* float_instance = (float*)instance;
            *float_instance = 3.14;
            printf("Float Singleton Instance: %f\n", *float_instance);
        }
    }

    free(instance);
    return 0;
}