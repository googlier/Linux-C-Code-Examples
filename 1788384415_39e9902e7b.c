#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* create_object(char* type) {
    if (strcmp(type, "circle") == 0) {
        return (void*)malloc(sizeof(int));
    } else if (strcmp(type, "rectangle") == 0) {
        return (void*)malloc(sizeof(int)*2);
    }
    return NULL;
}

void* clone_object(void* obj, char* type) {
    if (strcmp(type, "circle") == 0) {
        int* circle = (int*)obj;
        int* new_circle = (int*)malloc(sizeof(int));
        *new_circle = *circle;
        return new_circle;
    } else if (strcmp(type, "rectangle") == 0) {
        int* rect = (int*)obj;
        int* new_rect = (int*)malloc(sizeof(int)*2);
        new_rect[0] = rect[0];
        new_rect[1] = rect[1];
        return new_rect;
    }
    return NULL;
}

void destroy_object(void* obj, char* type) {
    if (strcmp(type, "circle") == 0 || strcmp(type, "rectangle") == 0) {
        free(obj);
    }
}

int main() {
    srand(time(NULL));

    char* type = (char*)malloc(sizeof(char)*10);
    snprintf(type, 10, "%s", (rand() % 2 == 0) ? "circle" : "rectangle");

    void* obj = create_object(type);

    if (type[0] == 'c') {
        int* circle = (int*)obj;
        *circle = rand() % 100;
    } else {
        int* rect = (int*)obj;
        rect[0] = rand() % 100;
        rect[1] = rand() % 100;
    }

    void* cloned_obj = clone_object(obj, type);

    if (type[0] == 'c') {
        int* circle = (int*)cloned_obj;
        printf("Original Circle: %d\n", *circle);
        printf("Cloned Circle: %d\n", *circle);
    } else {
        int* rect = (int*)cloned_obj;
        printf("Original Rectangle: %d x %d\n", rect[0], rect[1]);
        printf("Cloned Rectangle: %d x %d\n", rect[0], rect[1]);
    }

    destroy_object(obj, type);
    destroy_object(cloned_obj, type);

    free(type);

    return 0;
}