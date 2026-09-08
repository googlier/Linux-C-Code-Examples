#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

void* create_object(char* type) {
    if (strcmp(type, "SimpleFactory") == 0) {
        return malloc(sizeof(int));
    } else if (strcmp(type, "FactoryMethod") == 0) {
        return malloc(sizeof(int));
    } else {
        return NULL;
    }
}

void destroy_object(void* object, char* type) {
    if (strcmp(type, "SimpleFactory") == 0 || strcmp(type, "FactoryMethod") == 0) {
        free(object);
    }
}

void* SimpleFactory_create_object(int param) {
    return malloc(sizeof(int));
}

void SimpleFactory_destroy_object(void* object) {
    free(object);
}

void* FactoryMethod_create_object(int param) {
    return malloc(sizeof(int));
}

void FactoryMethod_destroy_object(void* object) {
    free(object);
}

int main() {
    srand(time(NULL));
    char* types[] = {"SimpleFactory", "FactoryMethod"};
    char* type = types[rand() % 2];

    void* object = create_object(type);
    if (object == NULL) {
        printf("Error creating object\n");
        return 1;
    }

    if (strcmp(type, "SimpleFactory") == 0) {
        SimpleFactory_destroy_object(object);
    } else if (strcmp(type, "FactoryMethod") == 0) {
        FactoryMethod_destroy_object(object);
    }

    return 0;
}