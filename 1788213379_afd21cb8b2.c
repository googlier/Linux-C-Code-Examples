#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* create_object(int type) {
    if (type == 1)
        return malloc(sizeof(int));
    else
        return malloc(sizeof(char));
}

void destroy_object(void* obj, int type) {
    if (type == 1)
        free(obj);
    else
        free(obj);
}

void* proxy_object(void* obj, int type, int method) {
    if (type == 1) {
        int* int_obj = (int*)obj;
        if (method == 1)
            return (void*)(*int_obj + 1);
        else
            return (void*)(*int_obj - 1);
    } else {
        char* char_obj = (char*)obj;
        if (method == 1)
            return (void*)(char_obj + 1);
        else
            return (void*)(char_obj - 1);
    }
}

int main() {
    srand(time(NULL));
    int type = rand() % 2 + 1;
    void* obj = create_object(type);
    if (type == 1)
        *(int*)obj = rand() % 100;
    else
        *(char*)obj = 'A' + rand() % 26;
    printf("Original Value: %d\n", *(int*)obj);
    void* new_obj = proxy_object(obj, type, 1);
    printf("Modified Value: %d\n", *(int*)new_obj);
    destroy_object(obj, type);
    return 0;
}