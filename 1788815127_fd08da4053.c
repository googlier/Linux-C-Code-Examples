#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

typedef struct {
    char* data;
    int size;
} String;

String* create_string(const char* init_data) {
    String* str = (String*)malloc(sizeof(String));
    str->data = strdup(init_data);
    str->size = strlen(init_data);
    return str;
}

void free_string(String* str) {
    free(str->data);
    free(str);
}

String* string_concat(String* str1, String* str2) {
    String* result = create_string(str1->data);
    strcat(result->data, str2->data);
    result->size = strlen(result->data);
    return result;
}

int main() {
    String* str1 = create_string("Hello, ");
    String* str2 = create_string("world!");
    String* result = string_concat(str1, str2);
    printf("%s\n", result->data);
    free_string(str1);
    free_string(str2);
    free_string(result);
    return 0;
}