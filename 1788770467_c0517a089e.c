#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* createObject(int type) {
    if (type == 1) {
        return malloc(sizeof(int));
    } else if (type == 2) {
        return malloc(sizeof(float));
    } else if (type == 3) {
        return malloc(sizeof(char));
    }
    return NULL;
}

void destroyObject(void* obj, int type) {
    if (type == 1) {
        free((int*)obj);
    } else if (type == 2) {
        free((float*)obj);
    } else if (type == 3) {
        free((char*)obj);
    }
}

int main() {
    srand(time(NULL));
    int type = rand() % 3 + 1;
    void* obj = createObject(type);
    if (obj != NULL) {
        if (type == 1) {
            int* intObj = (int*)obj;
            *intObj = rand() % 100;
            printf("Integer value: %d\n", *intObj);
        } else if (type == 2) {
            float* floatObj = (float*)obj;
            *floatObj = (float)rand() / RAND_MAX * 100.0;
            printf("Float value: %f\n", *floatObj);
        } else if (type == 3) {
            char* charObj = (char*)obj;
            *charObj = 'A' + rand() % 26;
            printf("Character value: %c\n", *charObj);
        }
        destroyObject(obj, type);
    } else {
        printf("Failed to create object\n");
    }
    return 0;
}