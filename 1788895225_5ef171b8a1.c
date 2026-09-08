#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 100

typedef struct {
    char *data;
    int length;
} String;

String *create_string(const char *str) {
    String *s = (String *)malloc(sizeof(String));
    s->length = strlen(str);
    s->data = (char *)malloc((s->length + 1) * sizeof(char));
    strcpy(s->data, str);
    return s;
}

void destroy_string(String *s) {
    free(s->data);
    free(s);
}

String *concatenate_strings(String *s1, String *s2) {
    String *result = create_string("");
    strcat(result->data, s1->data);
    strcat(result->data, s2->data);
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