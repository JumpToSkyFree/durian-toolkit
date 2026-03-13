#ifndef DURIAN_BACKEND_H
#define DURIAN_BACKEND_H

#include <durian.h>
#include <stdbool.h>
#include <stdint.h>

typedef void (*durian_backend_init_func)(void *data, int32_t *result);
typedef void (*durian_backend_destroy_func)(void *data, int32_t *result);

typedef struct durian_backend {
  durian_backend_init_func init;
  durian_backend_destroy_func destroy;
  char *name;
  char *version;
} durian_backend_t;

#endif
