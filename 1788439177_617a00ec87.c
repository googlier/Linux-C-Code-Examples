#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* createInstance(int type) {
    if (type == 0) {
        return malloc(sizeof(int));
    } else if (type == 1) {
        return malloc(sizeof(float));
    } else {
        return malloc(sizeof(double));
    }
}

void destroyInstance(void* instance) {
    free(instance);
}

void* getInstance(int type) {
    return createInstance(type);
}

int main() {
    srand(time(0));
    int type = rand() % 3;
    void* instance = getInstance(type);

    if (type == 0) {
        *(int*)instance = 42;
        printf("Int value: %d\n", *(int*)instance);
    } else if (type == 1) {
        *(float*)instance = 3.14f;
        printf("Float value: %f\n", *(float*)instance);
    } else {
        *(double*)instance = 2.71828;
        printf("Double value: %lf\n", *(double*)instance);
    }

    destroyInstance(instance);
    return 0;
}