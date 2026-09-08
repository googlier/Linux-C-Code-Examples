#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* factory(int type) {
    if (type == 1) {
        return malloc(sizeof(int));
    } else if (type == 2) {
        return malloc(sizeof(char));
    } else {
        return NULL;
    }
}

void* simple_factory(int type) {
    void* obj = factory(type);
    if (obj != NULL) {
        if (type == 1) {
            int* int_obj = (int*)obj;
            *int_obj = rand();
        } else if (type == 2) {
            char* char_obj = (char*)obj;
            *char_obj = 'A' + rand() % 26;
        }
    }
    return obj;
}

int main() {
    srand(time(NULL));
    int* int_obj = (int*)simple_factory(1);
    char* char_obj = (char*)simple_factory(2);
    printf("Random integer: %d\n", *int_obj);
    printf("Random character: %c\n", *char_obj);
    free(int_obj);
    free(char_obj);
    return 0;
}