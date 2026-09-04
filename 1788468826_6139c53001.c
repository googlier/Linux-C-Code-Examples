#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* createRandomObject(int type) {
    if (type == 1) {
        return malloc(sizeof(int));
    } else if (type == 2) {
        return malloc(sizeof(double));
    } else {
        return NULL;
    }
}

void destroyRandomObject(void* obj, int type) {
    if (obj != NULL) {
        if (type == 1) {
            free((int*)obj);
        } else if (type == 2) {
            free((double*)obj);
        }
    }
}

int getRandomType() {
    return rand() % 2 + 1;
}

int main() {
    srand(time(NULL));

    int* intObj = (int*)createRandomObject(getRandomType());
    if (intObj != NULL) {
        *intObj = rand();
        printf("Integer object created: %d\n", *intObj);
        destroyRandomObject(intObj, 1);
    }

    double* doubleObj = (double*)createRandomObject(getRandomType());
    if (doubleObj != NULL) {
        *doubleObj = (double)rand() / RAND_MAX;
        printf("Double object created: %f\n", *doubleObj);
        destroyRandomObject(doubleObj, 2);
    }

    return 0;
}