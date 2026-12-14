#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include "ibtree.h"

static int compare_ints(int left, int right)
{
    return (left > right) - (left < right);
}

static int read_integer(int *number)
{
    char line[100];
    char *end;
    long value;

    if (fgets(line, sizeof(line), stdin) == NULL)
        return 0;

    errno = 0;
    value = strtol(line, &end, 10);
    if (line == end || errno == ERANGE || value < INT_MIN || value > INT_MAX)
        return 0;

    while (isspace((unsigned char)*end))
        ++end;
    if (*end != '\0')
        return 0;

    *number = (int)value;
    return 1;
}

int main(void)
{
    int key, data;
    IBTREE tree;

    if (!ibtree_create(&tree, compare_ints, 10))
        return EXIT_FAILURE;

    while (1) {
        printf("enter key (or RETURN if done): ");
        if (!read_integer(&key))
            break;

        if (ibtree_find(&tree, key, &data))
            printf("    %d = %d\n", key, data);
        else
            printf("    %d - not found\n", key);

        printf("    enter new value (or RETURN if none): ");
        if (read_integer(&data) && !ibtree_update(&tree, key, data)) {
            ibtree_free(&tree);
            return EXIT_FAILURE;
        }
    }

    printf("final tree\n");
    ibtree_rewind(&tree);
    while (ibtree_next(&tree, &key, &data))
        printf("%d:%d\n", key, data);

    ibtree_free(&tree);
    return EXIT_SUCCESS;
}
