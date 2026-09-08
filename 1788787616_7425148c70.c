#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 100

typedef struct {
    char *text;
    int length;
} String;

String create_string(char *text) {
    String s;
    s.text = strdup(text);
    s.length = strlen(text);
    return s;
}

void free_string(String *s) {
    free(s->text);
    s->text = NULL;
    s->length = 0;
}

typedef struct {
    String *strings;
    int size;
} StringList;

StringList create_string_list() {
    StringList sl;
    sl.strings = NULL;
    sl.size = 0;
    return sl;
}

void add_string(StringList *sl, String s) {
    sl->strings = realloc(sl->strings, (sl->size + 1) * sizeof(String));
    sl->strings[sl->size++] = s;
}

void free_string_list(StringList *sl) {
    for (int i = 0; i < sl->size; i++) {
        free_string(&sl->strings[i]);
    }
    free(sl->strings);
    sl->strings = NULL;
    sl->size = 0;
}

void reverse_string(String *s) {
    for (int i = 0, j = s->length - 1; i < j; i++, j--) {
        char temp = s->text[i];
        s->text[i] = s->text[j];
        s->text[j] = temp;
    }
}

void print_string_list(StringList *sl) {
    for (int i = 0; i < sl->size; i++) {
        printf("%s ", sl->strings[i].text);
    }
    printf("\n");
}

int main() {
    StringList sl = create_string_list();
    add_string(&sl, create_string("Hello"));
    add_string(&sl, create_string("World"));
    add_string(&sl, create_string("C Programming"));

    print_string_list(&sl);

    for (int i = 0; i < sl.size; i++) {
        reverse_string(&sl.strings[i]);
    }

    print_string_list(&sl);

    free_string_list(&sl);

    return 0;
}