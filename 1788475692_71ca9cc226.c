#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 100

typedef struct {
    char *data;
    size_t len;
} String;

String* create_string(const char *str) {
    String *s = (String*)malloc(sizeof(String));
    s->data = strdup(str);
    s->len = strlen(str);
    return s;
}

void destroy_string(String *s) {
    free(s->data);
    free(s);
}

void reverse_string(String *s) {
    char *start = s->data;
    char *end = start + s->len - 1;
    while (start < end) {
        char temp = *start;
        *start = *end;
        *end = temp;
        start++;
        end--;
    }
}

int compare_strings(const String *s1, const String *s2) {
    return strcmp(s1->data, s2->data);
}

void print_string(const String *s) {
    printf("%.*s\n", (int)s->len, s->data);
}

int main() {
    srand(time(NULL));

    String *str1 = create_string("Hello");
    String *str2 = create_string("World");

    printf("Original strings:\n");
    print_string(str1);
    print_string(str2);

    reverse_string(str1);
    reverse_string(str2);

    printf("Reversed strings:\n");
    print_string(str1);
    print_string(str2);

    int result = compare_strings(str1, str2);
    if (result < 0) {
        printf("str1 is less than str2\n");
    } else if (result > 0) {
        printf("str1 is greater than str2\n");
    } else {
        printf("str1 is equal to str2\n");
    }

    destroy_string(str1);
    destroy_string(str2);

    return 0;
}