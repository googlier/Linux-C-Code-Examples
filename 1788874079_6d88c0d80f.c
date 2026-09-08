#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* create_object(int type) {
    if (type == 1) {
        return malloc(sizeof(int));
    } else {
        return malloc(sizeof(char));
    }
}

void delete_object(void* obj) {
    free(obj);
}

int main() {
    srand(time(0));
    int type = rand() % 2 + 1;
    void* obj = create_object(type);

    if (type == 1) {
        int* int_obj = (int*)obj;
        *int_obj = rand() % 100;
        printf("Integer object created with value: %d\n", *int_obj);
    } else {
        char* char_obj = (char*)obj;
        *char_obj = 'A' + rand() % 26;
        printf("Character object created with value: %c\n", *char_obj);
    }

    delete_object(obj);

    return 0;
}