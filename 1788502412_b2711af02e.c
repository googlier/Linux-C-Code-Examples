#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void* factory_method(int type) {
    if (type == 0)
        return malloc(sizeof(int));
    else
        return malloc(sizeof(char));
}

void display_result(void* obj, int type) {
    if (type == 0) {
        int* int_ptr = (int*)obj;
        *int_ptr = rand() % 100;
        printf("Random integer: %d\n", *int_ptr);
    } else {
        char* char_ptr = (char*)obj;
        *char_ptr = 'A' + rand() % 26;
        printf("Random character: %c\n", *char_ptr);
    }
}

int main() {
    srand(time(NULL));
    int type = rand() % 2;
    void* obj = factory_method(type);
    display_result(obj, type);
    free(obj);
    return 0;
}