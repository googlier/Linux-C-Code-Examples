#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* factory(const char* type) {
    if (strcmp(type, "square") == 0) {
        return malloc(sizeof(int));
    } else if (strcmp(type, "circle") == 0) {
        return malloc(sizeof(float));
    }
    return NULL;
}

void* prototype(const char* type, void* obj) {
    if (strcmp(type, "square") == 0) {
        int* square = (int*)obj;
        *square = 10;
        return obj;
    } else if (strcmp(type, "circle") == 0) {
        float* circle = (float*)obj;
        *circle = 3.14;
        return obj;
    }
    return NULL;
}

void* clone(void* obj) {
    return prototype("square", obj);
}

int main() {
    srand(time(NULL));

    char* shape = "square";
    void* obj = factory(shape);
    void* cloned_obj = clone(obj);

    printf("Original Object: %d\n", *(int*)obj);
    printf("Cloned Object: %d\n", *(int*)cloned_obj);

    free(obj);
    free(cloned_obj);

    return 0;
}