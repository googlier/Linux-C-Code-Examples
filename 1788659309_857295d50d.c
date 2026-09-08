#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 256

typedef struct {
    char *data;
} String;

String* create_string(const char *str) {
    String *new_string = (String*)malloc(sizeof(String));
    new_string->data = (char*)malloc((strlen(str) + 1) * sizeof(char));
    strcpy(new_string->data, str);
    return new_string;
}

void free_string(String *str) {
    free(str->data);
    free(str);
}

String* concatenate(String *s1, String *s2) {
    String *result = create_string("");
    result->data = (char*)realloc(result->data, (strlen(result->data) + strlen(s1->data) + strlen(s2->data) + 1) * sizeof(char));
    strcat(result->data, s1->data);
    strcat(result->data, s2->data);
    return result;
}

int main() {
    String *str1 = create_string("Hello");
    String *str2 = create_string("World");
    String *result = concatenate(str1, str2);
    printf("%s\n", result->data);
    free_string(str1);
    free_string(str2);
    free_string(result);
    return 0;
}