#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

typedef struct {
    char* data;
} String;

typedef struct {
    String** elements;
    int count;
} StringList;

void init_string(String* str, const char* initial_data) {
    str->data = strdup(initial_data);
}

void free_string(String* str) {
    free(str->data);
}

void init_string_list(StringList* list) {
    list->elements = NULL;
    list->count = 0;
}

void add_to_list(StringList* list, String* str) {
    list->count++;
    list->elements = realloc(list->elements, list->count * sizeof(String*));
    list->elements[list->count - 1] = str;
}

void free_string_list(StringList* list) {
    for (int i = 0; i < list->count; i++) {
        free_string(list->elements[i]);
    }
    free(list->elements);
}

void shuffle_string_list(StringList* list) {
    srand(time(NULL));
    for (int i = list->count - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        String* temp = list->elements[i];
        list->elements[i] = list->elements[j];
        list->elements[j] = temp;
    }
}

void print_string_list(StringList* list) {
    for (int i = 0; i < list->count; i++) {
        printf("%s\n", list->elements[i]->data);
    }
}

int main() {
    StringList list;
    init_string_list(&list);

    init_string(&list.elements[0], "Hello");
    init_string(&list.elements[1], "World");
    init_string(&list.elements[2], "This");
    init_string(&list.elements[3], "Is");
    init_string(&list.elements[4], "A");
    init_string(&list.elements[5], "Random");
    init_string(&list.elements[6], "Programming");
    init_string(&list.elements[7], "Problem");

    shuffle_string_list(&list);
    print_string_list(&list);

    free_string_list(&list);

    return 0;
}