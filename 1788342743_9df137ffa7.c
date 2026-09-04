#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256

typedef struct {
    char *data;
    int length;
} String;

String* create_string(const char *initial_data) {
    String *str = (String*)malloc(sizeof(String));
    str->data = strdup(initial_data);
    str->length = strlen(initial_data);
    return str;
}

void free_string(String *str) {
    free(str->data);
    free(str);
}

String* concatenate(String *str1, String *str2) {
    String *result = create_string(str1->data);
    strncat(result->data, str2->data, MAX_LENGTH - result->length - 1);
    result->length += str2->length;
    return result;
}

void reverse_string(String *str) {
    char temp;
    for (int i = 0; i < str->length / 2; i++) {
        temp = str->data[i];
        str->data[i] = str->data[str->length - i - 1];
        str->data[str->length - i - 1] = temp;
    }
}

int main() {
    String *str1 = create_string("Hello");
    String *str2 = create_string("World");
    String *concat = concatenate(str1, str2);
    reverse_string(concat);
    printf("Concatenated and reversed: %s\n", concat->data);
    free_string(str1);
    free_string(str2);
    free_string(concat);
    return 0;
}