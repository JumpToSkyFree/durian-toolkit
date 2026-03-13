#include "xdg-shell-client-protocol.h"
#include <assert.h>
#include <backend/backend.h>
#include <backend/backend_wl.h>
#include <durian.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <wayland-client-core.h>
#include <wayland-client-protocol.h>
#include <wayland-client.h>

typedef struct durian_backend_wayland_context {
  struct wl_compositor *compositor;
  struct wl_registry *registry;
  struct wl_registry_listener registry_listener;
  struct wl_seat *seat;
  struct xdg_wm_base *shell;
  int32_t result;
  void *other;
} durian_backend_wayland_context_t;

typedef struct durian_backend_wayland {
  durian_backend_t backend;
  struct wl_display *display;
  durian_backend_wayland_init_params_t params;
  durian_backend_wayland_context_t *context;
  bool did_setup;
} durian_backend_wayland_t;

static void __wayland_global_registry_handler(void *data,
                                              struct wl_registry *registry,
                                              uint32_t id,
                                              const char *interface,
                                              uint32_t version) {
  UNUSED(version);
  durian_backend_wayland_context_t *context = data;
  if (strcmp(interface, wl_compositor_interface.name) == 0) {
    context->compositor =
        wl_registry_bind(registry, id, &wl_compositor_interface, 1);
    if (!context->compositor) {
      context->result = DURIAN_BACKEND_ERROR_COMPOSITOR_NOT_SET;
      return;
    }
  } else if (strcmp(interface, xdg_wm_base_interface.name) == 0) {
    context->shell = wl_registry_bind(registry, id, &xdg_wm_base_interface, 1);
    if (!context->shell) {
      context->result = DURIAN_BACKEND_ERROR_SHELL_NOT_SET;
      return;
    }
  } else if (strcmp(interface, wl_seat_interface.name)) {
    context->seat = wl_registry_bind(registry, id, &wl_seat_interface, 1);
    if (!context->seat) {
      context->result = DURIAN_BACKEND_ERROR_SEAT_NOT_SET;
      return;
    }
  }
  context->result = DURIAN_SUCCESS;
}

static void __wayland_global_registry_remover(void *data,
                                              struct wl_registry *registry,
                                              uint32_t id) {
  UNUSED(data);
  UNUSED(registry);
  UNUSED(id);
  return;
}

void durian_backend_init_wayland(void *data, int32_t *result) {
  DR_ASSERT(data);
  durian_backend_wayland_t *backend = data;
  backend->display = wl_display_connect(backend->params.display_name);
  if (!backend->display) {
    DR_SET_RESULT(DURIAN_BACKEND_ERROR_CONNECTION_FAILED);
    return;
  }
  DR_SET_RESULT(DURIAN_SUCCESS);
}

void durian_backend_destroy_wayland(void *data, int32_t *result) {
  DR_ASSERT(data);
  durian_backend_wayland_t *backend = data;
  if (backend->display)
    wl_display_disconnect(backend->display);
  DR_SET_RESULT(DURIAN_SUCCESS);
}

durian_backend_wayland_t *
durian_backend_wl_init(durian_backend_wayland_init_params_t params,
                       int32_t *result) {
  // Setup the backend structure and initializing the default values.
  durian_backend_wayland_t *backend = malloc(sizeof(durian_backend_wayland_t));
  if (!backend)
    DR_SET_RESULT_R_NULL(DURIAN_ERROR_ALLOC_FAIL);
  backend->did_setup = false;
  backend->context = malloc(sizeof(durian_backend_wayland_context_t));
  if (!backend->context) {
    free(backend);
    DR_SET_RESULT_R_NULL(DURIAN_ERROR_ALLOC_FAIL);
  }
  backend->params = params;
  backend->backend.name = "wayland";
#ifdef DURIAN_BACKEND_WAYLAND_VERSION
  backend->backend.version = DURIAN_BACKEND_WAYLAND_VERSION;
#else
  backend->backend.version = NULL;
#endif
  backend->backend.init = durian_backend_init_wayland;
  backend->backend.destroy = durian_backend_destroy_wayland;
  if (result)
    *result = DURIAN_SUCCESS;
  return backend;
}

void durian_backend_wl_setup(durian_backend_wayland_t *backend,
                             int32_t *result) {
  DR_ASSERT(backend);
  backend->did_setup = true;
  int local_result;
  backend->backend.init(backend, &local_result);
  if (local_result != DURIAN_SUCCESS) {
    if (result)
      *result = local_result;
    return;
  }
  backend->context->registry_listener = (struct wl_registry_listener){
      .global = __wayland_global_registry_handler,
      .global_remove = __wayland_global_registry_remover,
  };
  backend->context->registry = wl_display_get_registry(backend->display);
  if (!backend->context->registry) {
    DR_SET_RESULT(DURIAN_BACKEND_ERROR_CONNECTION_FAILED);
  }
  wl_registry_add_listener(backend->context->registry,
                           &backend->context->registry_listener,
                           backend->context);
  wl_display_dispatch(backend->display);
  wl_display_roundtrip(backend->display);
  if (backend->context->result != DURIAN_SUCCESS) {
    if (result) {
      *result = backend->context->result;
      return;
    }
  }
  DR_SET_RESULT(DURIAN_SUCCESS);
}

void durian_backend_wl_destroy(durian_backend_wayland_t *backend,
                               int32_t *result) {
  DR_ASSERT(backend);
  DR_ASSERT(backend->did_setup);
  if (backend->context) {
    if (backend->context->compositor)
      wl_compositor_destroy(backend->context->compositor);
    if (backend->context->shell)
      xdg_wm_base_destroy(backend->context->shell);
    if (backend->context->registry)
      wl_registry_destroy(backend->context->registry);
    free(backend->context);
  }
  if (backend->did_setup) {
    backend->backend.destroy(backend, result);
  }
  free(backend);
}
