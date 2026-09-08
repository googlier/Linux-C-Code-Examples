#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* factory_method(int type) {
    void* object = NULL;
    if (type == 1) {
        object = malloc(sizeof(int));
        *((int*)object) = 10;
    } else if (type == 2) {
        object = malloc(sizeof(char));
        *((char*)object) = 'A';
    }
    return object;
}

int main() {
    srand(time(NULL));
    int type = rand() % 2 + 1;
    void* object = factory_method(type);

    if (type == 1) {
        printf("Integer object: %d\n", *((int*)object));
    } else if (type == 2) {
        printf("Character object: %c\n", *((char*)object));
    }

    free(object);
    return 0;
}