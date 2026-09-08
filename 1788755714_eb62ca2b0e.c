#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* simpleFactory(int type) {
    if (type == 1) {
        int* data = (int*)malloc(sizeof(int));
        *data = 10;
        return data;
    } else if (type == 2) {
        double* data = (double*)malloc(sizeof(double));
        *data = 3.14;
        return data;
    }
    return NULL;
}

void* (*factory)(int) = simpleFactory;

int main() {
    srand(time(0));

    int choice = rand() % 2 + 1;
    void* result = factory(choice);

    if (result != NULL) {
        if (choice == 1) {
            int* intPtr = (int*)result;
            printf("Random Number: %d\n", *intPtr);
            free(intPtr);
        } else if (choice == 2) {
            double* doublePtr = (double*)result;
            printf("Random Double: %.2f\n", *doublePtr);
            free(doublePtr);
        }
    } else {
        printf("Invalid choice\n");
    }

    return 0;
}