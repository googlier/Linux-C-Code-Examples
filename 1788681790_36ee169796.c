#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

typedef struct {
    char* data;
    int length;
} String;

typedef struct {
    String* strings;
    int size;
} StringList;

String* createString(const char* str) {
    String* s = (String*)malloc(sizeof(String));
    s->data = strdup(str);
    s->length = strlen(str);
    return s;
}

StringList* createStringList() {
    StringList* list = (StringList*)malloc(sizeof(StringList));
    list->strings = NULL;
    list->size = 0;
    return list;
}

void addStringToList(StringList* list, String* s) {
    list->strings = (String**)realloc(list->strings, (list->size + 1) * sizeof(String*));
    list->strings[list->size] = s;
    list->size++;
}

void printList(StringList* list) {
    for (int i = 0; i < list->size; i++) {
        printf("%s\n", list->strings[i]->data);
    }
}

void freeList(StringList* list) {
    for (int i = 0; i < list->size; i++) {
        free(list->strings[i]->data);
        free(list->strings[i]);
    }
    free(list->strings);
    free(list);
}

int main() {
    StringList* list = createStringList();
    addStringToList(list, createString("Hello"));
    addStringToList(list, createString("World"));
    printList(list);
    freeList(list);
    return 0;
}