#ifndef DURIAN_H
#define DURIAN_H

typedef enum {
  DURIAN_ERROR_PASED_WRONG_PARAM_VALUE = -2,
  DURIAN_ERROR_ALLOC_FAIL,
  DURIAN_SUCCESS = 0
} durian_backend_result_t;

#define UNUSED(x) (void)(x)
#define __DR_SET_RESULT(__result_name, value)                                  \
  if (__result_name) {                                                         \
    *__result_name = value;                                                    \
  }
#define DR_SET_RESULT(value) __DR_SET_RESULT(result, value)
#define __DR_SET_RESULT_R(__result_name, value, ret)                           \
  if (__result_name) {                                                         \
    *__result_name = value;                                                    \
    return ret;                                                                \
  }
#define DR_SET_RESULT_R_NULL(value) __DR_SET_RESULT_R(result, value, NULL)
#ifndef NDEBUG
#define DR_ASSERT(cond) assert(cond)
#else
#define DR_ASSERT(cond)                                                        \
  if (!(cond)) {                                                               \
    DR_SET_RESULT(DURIAN_ERROR_PASED_WRONG_PARAM_VALUE);                       \
    return;                                                                    \
  }
#endif

#endif
