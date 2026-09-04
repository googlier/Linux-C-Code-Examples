#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STR_LEN 100

typedef struct {
    char *data;
    size_t length;
} String;

String *create_string(const char *str) {
    String *s = (String *)malloc(sizeof(String));
    s->data = strdup(str);
    s->length = strlen(str);
    return s;
}

void free_string(String *s) {
    free(s->data);
    free(s);
}

String *string_concat(String *s1, String *s2) {
    String *result = (String *)malloc(sizeof(String));
    result->data = (char *)malloc(s1->length + s2->length + 1);
    strcpy(result->data, s1->data);
    strcat(result->data, s2->data);
    result->length = s1->length + s2->length;
    return result;
}

int main() {
    srand(time(NULL));
    const char *str1 = "Hello, ";
    const char *str2 = "world!";
    String *s1 = create_string(str1);
    String *s2 = create_string(str2);
    String *result = string_concat(s1, s2);
    printf("%s\n", result->data);
    free_string(s1);
    free_string(s2);
    free_string(result);
    return 0;
}