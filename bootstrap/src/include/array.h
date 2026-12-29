/*
 * {
 *      .data = Array of data,
 *      .len = Length of data,
 *      .cap = Capacity of data
 * }
 *
 */

#ifndef ARRAY_H_
#define ARRAY_H_

#include <stdlib.h>

#define array_push(arr, val)                                                   \
    do {                                                                       \
        if ((arr)->len == (arr)->cap) {                                        \
            (arr)->data =                                                      \
                realloc((arr)->data, (arr)->cap * sizeof((arr)->data[0]) * 2); \
            (arr)->cap *= 2;                                                   \
        }                                                                      \
        (arr)->data[(arr)->len++] = val;                                       \
    } while (0)

#define array_init(arr, capacity)                                              \
    do {                                                                       \
        (arr)->cap = (capacity);                                               \
        (arr)->data = calloc((capacity), sizeof((arr)->data[0]));              \
    } while (0)

#define array_free(arr)                                                        \
    do {                                                                       \
        free((arr)->data);                                                     \
    } while (0)

#endif
