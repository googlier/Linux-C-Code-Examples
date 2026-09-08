#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* FactoryMethod(int type) {
    if (type == 1) {
        return malloc(sizeof(int));
    } else if (type == 2) {
        return malloc(sizeof(float));
    } else {
        return NULL;
    }
}

void FreeObject(void* obj, int type) {
    if (type == 1) {
        free(obj);
    } else if (type == 2) {
        free(obj);
    }
}

int main() {
    srand(time(NULL));
    int choice = rand() % 3;

    void* obj = FactoryMethod(choice);

    if (obj != NULL) {
        if (choice == 1) {
            printf("Created an int object\n");
        } else if (choice == 2) {
            printf("Created a float object\n");
        }
        FreeObject(obj, choice);
    } else {
        printf("Invalid choice\n");
    }

    return 0;
}