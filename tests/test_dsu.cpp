// Copyright 2026 Roman Malakhov

#include <gtest/gtest.h>

#include "../lib_dsu/lib_dsu.h"

TEST(TestDsu, dsucreates) { EXPECT_NO_THROW(DSU q(10)); }
