#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 100

typedef struct {
    char* data;
    int length;
} String;

String* create_string(const char* initial_data) {
    String* s = (String*)malloc(sizeof(String));
    s->data = strdup(initial_data);
    s->length = strlen(initial_data);
    return s;
}

void destroy_string(String* s) {
    free(s->data);
    free(s);
}

String* concatenate_strings(String* s1, String* s2) {
    String* result = (String*)malloc(sizeof(String));
    result->data = (char*)malloc((s1->length + s2->length + 1) * sizeof(char));
    strcpy(result->data, s1->data);
    strcat(result->data, s2->data);
    result->length = s1->length + s2->length;
    return result;
}

int main() {
    String* str1 = create_string("Hello, ");
    String* str2 = create_string("world!");
    String* result = concatenate_strings(str1, str2);
    printf("%s\n", result->data);
    destroy_string(str1);
    destroy_string(str2);
    destroy_string(result);
    return 0;
}