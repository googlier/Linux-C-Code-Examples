#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 100

typedef struct {
    char data[MAX_STR_LEN];
    size_t length;
} String;

typedef struct {
    String* strings;
    size_t size;
} StringList;

String* create_string(const char* str) {
    String* s = (String*)malloc(sizeof(String));
    s->length = strlen(str);
    strncpy(s->data, str, MAX_STR_LEN);
    return s;
}

StringList* create_string_list() {
    StringList* list = (StringList*)malloc(sizeof(StringList));
    list->strings = NULL;
    list->size = 0;
    return list;
}

void add_string(StringList* list, String* str) {
    list->strings = (String**)realloc(list->strings, (list->size + 1) * sizeof(String*));
    list->strings[list->size] = str;
    list->size++;
}

void print_strings(StringList* list) {
    for (size_t i = 0; i < list->size; i++) {
        printf("%s\n", list->strings[i]->data);
    }
}

void destroy_string(String* s) {
    free(s);
}

void destroy_string_list(StringList* list) {
    for (size_t i = 0; i < list->size; i++) {
        destroy_string(list->strings[i]);
    }
    free(list->strings);
    free(list);
}

int main() {
    StringList* list = create_string_list();
    add_string(list, create_string("Hello"));
    add_string(list, create_string("World"));
    print_strings(list);
    destroy_string_list(list);
    return 0;
}