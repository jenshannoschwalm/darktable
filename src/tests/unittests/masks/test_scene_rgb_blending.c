/*
    This file is part of darktable,
    Copyright (C) 2026 darktable developers.

    darktable is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.
*/

#include <float.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <cmocka.h>

#include "develop/blends/blendif_rgb_jzczhz.c"

#ifdef _WIN32
#include "win/main_wrapper.h"
#endif

static void test_fused_normal_blend(void **state)
{
  (void)state;
  const dt_aligned_pixel_t a = { -0x1.540e6ep+1f, 0.f, 0.f, 0.f };
  const dt_aligned_pixel_t b = { 0x1.3d3674p+2f, 0.f, 0.f, 0.f };
  const float mask[] = { 0x1.e18cc2p-2f };
  dt_aligned_pixel_t out;

  _blend_normal(a, b, 1.f, out, mask, 1);
  assert_true(out[0] == 0x1.d8d3d0p-1f);
  assert_true(out[3] == mask[0]);
}

static void test_normal_blend_extreme_values(void **state)
{
  (void)state;
  const dt_aligned_pixel_t a = { FLT_MAX, -FLT_MAX, 0.f, 0.f };
  const dt_aligned_pixel_t b = { -FLT_MAX, FLT_MAX, 0.f, 0.f };
  const float mask[] = { 0.5f };
  dt_aligned_pixel_t out;

  _blend_normal(a, b, 1.f, out, mask, 1);
  assert_true(out[0] == 0.f);
  assert_true(out[1] == 0.f);
  assert_true(out[3] == mask[0]);
}

int main(void)
{
  const struct CMUnitTest tests[] = {
    cmocka_unit_test(test_fused_normal_blend),
    cmocka_unit_test(test_normal_blend_extreme_values)
  };
  return cmocka_run_group_tests(tests, NULL, NULL);
}
