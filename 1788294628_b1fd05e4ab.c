#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* factory_method(int type) {
    if (type == 1) {
        return (void*)malloc(sizeof(int));
    } else if (type == 2) {
        return (void*)malloc(sizeof(char));
    } else {
        return (void*)malloc(sizeof(double));
    }
}

int main() {
    srand(time(0));
    int type = rand() % 3 + 1;
    void* obj = factory_method(type);

    if (type == 1) {
        int* i = (int*)obj;
        *i = rand() % 100;
        printf("Random Integer: %d\n", *i);
        free(i);
    } else if (type == 2) {
        char* c = (char*)obj;
        *c = 'A' + rand() % 26;
        printf("Random Character: %c\n", *c);
        free(c);
    } else {
        double* d = (double*)obj;
        *d = (double)rand() / RAND_MAX;
        printf("Random Double: %f\n", *d);
        free(d);
    }

    return 0;
}