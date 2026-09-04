#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* factory_method(int type) {
    if (type == 1) {
        return malloc(sizeof(int));
    } else if (type == 2) {
        return malloc(sizeof(char));
    } else {
        return NULL;
    }
}

void* simple_factory(int type) {
    void* product = factory_method(type);
    if (product != NULL) {
        switch (type) {
            case 1:
                * (int*)product = 10;
                break;
            case 2:
                * (char*)product = 'A';
                break;
        }
    }
    return product;
}

int main() {
    srand(time(NULL));
    int type = rand() % 3;
    void* product = simple_factory(type);
    if (product != NULL) {
        if (type == 1) {
            printf("Integer value: %d\n", * (int*)product);
        } else if (type == 2) {
            printf("Character value: %c\n", * (char*)product);
        }
        free(product);
    }
    return 0;
}