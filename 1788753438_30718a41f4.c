#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 10

void* factory(int type) {
    if(type == 0) {
        return malloc(sizeof(int));
    } else if(type == 1) {
        return malloc(sizeof(char));
    } else {
        return NULL;
    }
}

void delete(void* obj, int type) {
    if(type == 0) {
        free(obj);
    } else if(type == 1) {
        free(obj);
    }
}

int main() {
    srand(time(NULL));

    void* obj = factory(rand() % 2);

    if(obj == NULL) {
        printf("Invalid object type\n");
        return 1;
    }

    if(rand() % 2 == 0) {
        *((int*)obj) = rand() % MAX;
        printf("Integer value: %d\n", *((int*)obj));
    } else {
        *((char*)obj) = 'A' + rand() % 26;
        printf("Character value: %c\n", *((char*)obj));
    }

    delete(obj, rand() % 2);

    return 0;
}