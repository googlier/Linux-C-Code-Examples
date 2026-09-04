#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

typedef struct {
    char *data;
    int length;
} String;

typedef struct {
    String *strings;
    int size;
    int capacity;
} StringList;

StringList* stringListCreate() {
    StringList *list = (StringList *)malloc(sizeof(StringList));
    list->strings = (String *)malloc(10 * sizeof(String));
    list->size = 0;
    list->capacity = 10;
    return list;
}

void stringListAdd(StringList *list, char *str) {
    if (list->size >= list->capacity) {
        list->capacity *= 2;
        list->strings = (String *)realloc(list->strings, list->capacity * sizeof(String));
    }
    list->strings[list->size].data = strdup(str);
    list->strings[list->size].length = strlen(str);
    list->size++;
}

void stringListPrint(StringList *list) {
    for (int i = 0; i < list->size; i++) {
        printf("%s\n", list->strings[i].data);
    }
}

void stringListFree(StringList *list) {
    for (int i = 0; i < list->size; i++) {
        free(list->strings[i].data);
    }
    free(list->strings);
    free(list);
}

int main() {
    StringList *list = stringListCreate();
    stringListAdd(list, "Hello");
    stringListAdd(list, "World");
    stringListPrint(list);
    stringListFree(list);
    return 0;
}