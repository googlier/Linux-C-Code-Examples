#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

typedef struct {
    char *data;
} String;

String *create_string(char *initial_data) {
    String *str = (String *)malloc(sizeof(String));
    str->data = strdup(initial_data);
    return str;
}

void append_string(String *str, char *append_data) {
    str->data = (char *)realloc(str->data, strlen(str->data) + strlen(append_data) + 1);
    strcat(str->data, append_data);
}

void print_string(String *str) {
    printf("%s\n", str->data);
}

void free_string(String *str) {
    free(str->data);
    free(str);
}

int main() {
    String *str = create_string("Hello");
    append_string(str, ", ");
    append_string(str, "World!");
    print_string(str);
    free_string(str);
    return 0;
}