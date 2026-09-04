#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* factory(const char* type) {
    if (strcmp(type, "Shape") == 0) {
        return (void*)malloc(sizeof(int));
    } else if (strcmp(type, "Circle") == 0) {
        return (void*)malloc(sizeof(int) * 2);
    } else {
        return NULL;
    }
}

void* prototype(const void* obj, const char* type) {
    if (strcmp(type, "Shape") == 0) {
        int* shape = (int*)obj;
        return (void*)malloc(sizeof(int));
    } else if (strcmp(type, "Circle") == 0) {
        int* circle = (int*)obj;
        return (void*)malloc(sizeof(int) * 2);
    } else {
        return NULL;
    }
}

int main() {
    srand(time(0));
    const char* type = (rand() % 2 == 0) ? "Shape" : "Circle";
    void* obj = factory(type);
    void* clone = prototype(obj, type);
    free(obj);
    free(clone);
    return 0;
}