#ifndef DURIAN_BACKEND_WL_H
#define DURIAN_BACKEND_WL_H
#include <backend/backend.h>
#include <stdint.h>
#include <wayland-client-core.h>
#include <wayland-client-protocol.h>
#include <wayland-client.h>

typedef enum {
  DURIAN_BACKEND_ERROR_CONNECTION_FAILED = 1,
  DURIAN_BACKEND_ERROR_COMPOSITOR_NOT_SET,
  DURIAN_BACKEND_ERROR_SEAT_NOT_SET,
  DURIAN_BACKEND_ERROR_SHELL_NOT_SET,
} durian_backend_wl_result_t;

typedef struct durian_backend_wayland_context durian_backend_wayland_context_t;

typedef struct durian_backend_wayland_init_params {
  char *display_name;
} durian_backend_wayland_init_params_t;

typedef struct durian_backend_wayland durian_backend_wayland_t;

typedef bool (*durian_backend_custom_context_setup_func)(
    durian_backend_wayland_t *backend);

durian_backend_wayland_t *
durian_backend_wl_init(durian_backend_wayland_init_params_t params,
                       int32_t *result);
void durian_backend_wl_setup(durian_backend_wayland_t *backend,
                             int32_t *result);
void durian_backend_wl_destroy(durian_backend_wayland_t *backend,
                               int32_t *result);

#endif
