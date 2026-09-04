#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 100

typedef struct {
    char *data;
    int size;
} String;

String *create_string(const char *str) {
    String *new_string = (String *)malloc(sizeof(String));
    new_string->size = strlen(str);
    new_string->data = (char *)malloc(new_string->size + 1);
    strcpy(new_string->data, str);
    return new_string;
}

void destroy_string(String *str) {
    free(str->data);
    free(str);
}

String *concatenate_strings(String *str1, String *str2) {
    String *result = (String *)malloc(sizeof(String));
    result->size = str1->size + str2->size;
    result->data = (char *)malloc(result->size + 1);
    strcpy(result->data, str1->data);
    strcat(result->data, str2->data);
    return result;
}

int main() {
    String *str1 = create_string("Hello, ");
    String *str2 = create_string("World!");
    String *result = concatenate_strings(str1, str2);

    printf("%s\n", result->data);

    destroy_string(str1);
    destroy_string(str2);
    destroy_string(result);

    return 0;
}