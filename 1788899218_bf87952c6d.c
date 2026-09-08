#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

void* clone(void* obj, size_t size) {
    void* copy = malloc(size);
    if (copy) {
        memcpy(copy, obj, size);
    }
    return copy;
}

typedef struct {
    char* data;
    size_t length;
} String;

String* create_string(const char* str) {
    String* str_obj = malloc(sizeof(String));
    if (str_obj) {
        str_obj->data = strdup(str);
        if (!str_obj->data) {
            free(str_obj);
            return NULL;
        }
        str_obj->length = strlen(str);
    }
    return str_obj;
}

void destroy_string(String* str_obj) {
    if (str_obj) {
        free(str_obj->data);
        free(str_obj);
    }
}

void print_string(const String* str_obj) {
    if (str_obj) {
        printf("%.*s\n", (int)str_obj->length, str_obj->data);
    }
}

int main() {
    srand(time(NULL));

    String* original = create_string("Hello, World!");
    if (!original) {
        fprintf(stderr, "Failed to create original string\n");
        return 1;
    }

    String* copy = (String*)clone(original, sizeof(String));
    if (!copy) {
        fprintf(stderr, "Failed to clone string\n");
        destroy_string(original);
        return 1;
    }

    print_string(original);
    print_string(copy);

    destroy_string(original);
    destroy_string(copy);

    return 0;
}