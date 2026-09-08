#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* factory_create(const char* type, int value) {
    if (strcmp(type, "Integer") == 0) {
        int* result = (int*)malloc(sizeof(int));
        *result = value;
        return result;
    } else if (strcmp(type, "Double") == 0) {
        double* result = (double*)malloc(sizeof(double));
        *result = (double)value;
        return result;
    }
    return NULL;
}

void factory_destroy(void* object, const char* type) {
    if (strcmp(type, "Integer") == 0) {
        free(object);
    } else if (strcmp(type, "Double") == 0) {
        free(object);
    }
}

int main() {
    srand(time(0));
    int choice = rand() % 2;
    int value = rand() % 100;

    void* object = factory_create(choice ? "Integer" : "Double", value);

    if (object != NULL) {
        if (choice) {
            int* intValue = (int*)object;
            printf("Created Integer: %d\n", *intValue);
        } else {
            double* doubleValue = (double*)object;
            printf("Created Double: %f\n", *doubleValue);
        }
        factory_destroy(object, choice ? "Integer" : "Double");
    }

    return 0;
}