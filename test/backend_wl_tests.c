#include "durian.h"
#include <backend/backend.h>
#include <backend/backend_wl.h>
#include <stdint.h>
#include <unity/unity.h>
#include <unity/unity_internals.h>

void setUp(void) {}
void tearDown(void) {}

void test_durian_wayland_backend_initialization(void) {
  // Testing successful initliazation of the wayland protocol.
  durian_backend_wayland_init_params_t params = {.display_name = NULL};
  int32_t result;
  durian_backend_wayland_t *backend = durian_backend_wl_init(params, &result);
  TEST_ASSERT_EQUAL(result, DURIAN_SUCCESS);
  durian_backend_wl_setup(backend, &result);
  TEST_ASSERT_EQUAL(result, DURIAN_SUCCESS);
  durian_backend_wl_destroy(backend, &result);

  // Testing failed initliazation of the wayland protocol.
  params.display_name = "JUNK";
  backend = durian_backend_wl_init(params, &result);
  TEST_ASSERT_EQUAL(result, DURIAN_SUCCESS);
  durian_backend_wl_setup(backend, &result);
  TEST_ASSERT_EQUAL(result, DURIAN_BACKEND_ERROR_CONNECTION_FAILED);
}

#ifdef NDEBUG
void test_durian_wayland_backend_null_initialization(void) {
  // Make sure that -DNDEBUG is passed as a parameter to the compiler while
  // building tests or this test will not pass.
  durian_backend_wayland_init_params_t params = {.display_name = NULL};
  int32_t result;
  durian_backend_wayland_t *backend = durian_backend_wl_init(params, &result);
  UNUSED(backend);
  TEST_ASSERT_EQUAL(result, DURIAN_SUCCESS);
  durian_backend_wl_setup(NULL, &result);
  TEST_ASSERT_EQUAL(result, DURIAN_ERROR_PASED_WRONG_PARAM_VALUE);
  durian_backend_wl_destroy(NULL, &result);

  // Testing failed initliazation of the wayland protocol.
  params.display_name = "JUNK";
  backend = durian_backend_wl_init(params, &result);
  TEST_ASSERT_EQUAL(result, DURIAN_SUCCESS);
  durian_backend_wl_setup(NULL, &result);
  TEST_ASSERT_EQUAL(result, DURIAN_ERROR_PASED_WRONG_PARAM_VALUE);
  durian_backend_wl_destroy(NULL, &result);
}
#endif

int main(void) {
  UNITY_BEGIN();
  RUN_TEST(test_durian_wayland_backend_initialization);
#ifdef NDEBUG
  RUN_TEST(test_durian_wayland_backend_null_initialization);
#endif
  return UNITY_END();
}
