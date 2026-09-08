#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256

typedef struct {
    char *data;
    int size;
    int capacity;
} String;

String* string_new() {
    String *str = (String*)malloc(sizeof(String));
    str->data = (char*)malloc(1);
    str->data[0] = '\0';
    str->size = 0;
    str->capacity = 1;
    return str;
}

void string_append(String *str, char *append) {
    int len = strlen(append);
    if (str->size + len + 1 > str->capacity) {
        str->capacity = str->size + len + 1;
        str->data = (char*)realloc(str->data, str->capacity);
    }
    strcat(str->data, append);
    str->size += len;
}

void string_free(String *str) {
    free(str->data);
    free(str);
}

int main() {
    String *input = string_new();
    printf("Enter a string: ");
    fgets(input->data, MAX_LINE_LENGTH, stdin);
    input->size = strlen(input->data);
    input->data[input->size - 1] = '\0';

    String *output = string_new();
    for (int i = input->size - 1; i >= 0; i--) {
        string_append(output, &input->data[i]);
    }

    printf("Reversed string: %s\n", output->data);

    string_free(input);
    string_free(output);
    return 0;
}