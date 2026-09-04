#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int size;
    char data[MAX_SIZE];
} String;

typedef struct {
    String *strings;
    int count;
} StringList;

void StringList_init(StringList *list) {
    list->strings = (String*)malloc(sizeof(String) * MAX_SIZE);
    list->count = 0;
}

void StringList_add(StringList *list, String *str) {
    if (list->count < MAX_SIZE) {
        list->strings[list->count++] = *str;
    }
}

void StringList_print(StringList *list) {
    for (int i = 0; i < list->count; i++) {
        printf("%s\n", list->strings[i].data);
    }
}

int main() {
    StringList list;
    StringList_init(&list);

    for (int i = 0; i < 10; i++) {
        String str;
        str.size = rand() % 50;
        for (int j = 0; j < str.size; j++) {
            str.data[j] = 'a' + rand() % 26;
        }
        str.data[str.size] = '\0';
        StringList_add(&list, &str);
    }

    StringList_print(&list);

    return 0;
}