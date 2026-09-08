#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* simpleFactory(int type) {
    void* instance;
    if(type == 1) {
        instance = malloc(sizeof(int));
        * (int*) instance = 10;
    } else if(type == 2) {
        instance = malloc(sizeof(char));
        *(char*) instance = 'A';
    } else {
        instance = malloc(sizeof(float));
        * (float*) instance = 3.14;
    }
    return instance;
}

int main() {
    srand(time(0));
    int type = rand() % 3 + 1;
    void* object = simpleFactory(type);

    if(type == 1) {
        int* intObj = (int*) object;
        printf("Integer Object: %d\n", *intObj);
    } else if(type == 2) {
        char* charObj = (char*) object;
        printf("Character Object: %c\n", *charObj);
    } else {
        float* floatObj = (float*) object;
        printf("Float Object: %f\n", *floatObj);
    }

    free(object);
    return 0;
}