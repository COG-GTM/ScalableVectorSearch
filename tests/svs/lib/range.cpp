/*
 * Copyright 2023 Intel Corporation
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

// stl - include cassert before range.h since range.h uses assert
#include <cassert>

// header under test
#include "svs/lib/range.h"

// catch2
#include "catch2/catch_test_macros.hpp"

// stl
#include <array>
#include <cmath>
#include <vector>

CATCH_TEST_CASE("Range", "[lib][range]") {
    CATCH_SECTION("DivideBy Functor") {
        svs::range::DivideBy<int> div_by_2{2};
        CATCH_REQUIRE(div_by_2(10) == 5);
        CATCH_REQUIRE(div_by_2(20) == 10);
        CATCH_REQUIRE(div_by_2(7) == 3);

        svs::range::DivideBy<double> div_by_2_5{2.5};
        CATCH_REQUIRE(div_by_2_5(10.0) == 4.0);
        CATCH_REQUIRE(div_by_2_5(5.0) == 2.0);

        // Test with different input types
        svs::range::DivideBy<float> div_by_4{4.0f};
        CATCH_REQUIRE(div_by_4(8.0f) == 2.0f);
        CATCH_REQUIRE(div_by_4(16) == 4.0f);
    }

    CATCH_SECTION("MulBy Functor") {
        svs::range::MulBy<int> mul_by_3{3};
        CATCH_REQUIRE(mul_by_3(5) == 15);
        CATCH_REQUIRE(mul_by_3(10) == 30);
        CATCH_REQUIRE(mul_by_3(0) == 0);

        svs::range::MulBy<double> mul_by_1_5{1.5};
        CATCH_REQUIRE(mul_by_1_5(10.0) == 15.0);
        CATCH_REQUIRE(mul_by_1_5(4.0) == 6.0);

        // Test with different input types
        svs::range::MulBy<float> mul_by_2{2.0f};
        CATCH_REQUIRE(mul_by_2(3.5f) == 7.0f);
        CATCH_REQUIRE(mul_by_2(0.0f) == 0.0f);
    }

    CATCH_SECTION("Inverse Functor") {
        svs::range::Inverse inv{};

        CATCH_REQUIRE(inv(1.0) == 1.0);
        CATCH_REQUIRE(inv(2.0) == 0.5);
        CATCH_REQUIRE(inv(4.0) == 0.25);
        CATCH_REQUIRE(inv(0.5) == 2.0);

        // Test with float
        CATCH_REQUIRE(inv(2.0f) == 0.5f);
        CATCH_REQUIRE(inv(5.0f) == 0.2f);
    }

    CATCH_SECTION("Sqrt Functor") {
        svs::range::Sqrt sqrt_fn{};

        CATCH_REQUIRE(sqrt_fn(4.0) == 2.0);
        CATCH_REQUIRE(sqrt_fn(9.0) == 3.0);
        CATCH_REQUIRE(sqrt_fn(16.0) == 4.0);
        CATCH_REQUIRE(sqrt_fn(1.0) == 1.0);
        CATCH_REQUIRE(sqrt_fn(0.0) == 0.0);

        // Test with float
        CATCH_REQUIRE(sqrt_fn(25.0f) == 5.0f);
        CATCH_REQUIRE(sqrt_fn(100.0f) == 10.0f);
    }

    CATCH_SECTION("Transform - Two Ranges") {
        std::vector<int> in{1, 2, 3, 4, 5};
        std::vector<int> out(5);

        svs::range::transform(in, out, svs::range::MulBy<int>{2});

        CATCH_REQUIRE(out[0] == 2);
        CATCH_REQUIRE(out[1] == 4);
        CATCH_REQUIRE(out[2] == 6);
        CATCH_REQUIRE(out[3] == 8);
        CATCH_REQUIRE(out[4] == 10);

        // Original should be unchanged
        CATCH_REQUIRE(in[0] == 1);
        CATCH_REQUIRE(in[4] == 5);
    }

    CATCH_SECTION("Transform - In Place") {
        std::vector<double> range{2.0, 4.0, 8.0, 16.0};

        svs::range::transform(range, svs::range::DivideBy<double>{2.0});

        CATCH_REQUIRE(range[0] == 1.0);
        CATCH_REQUIRE(range[1] == 2.0);
        CATCH_REQUIRE(range[2] == 4.0);
        CATCH_REQUIRE(range[3] == 8.0);
    }

    CATCH_SECTION("Negate - Two Ranges") {
        std::vector<int> in{1, -2, 3, -4, 5};
        std::vector<int> out(5);

        svs::range::negate(in, out);

        CATCH_REQUIRE(out[0] == -1);
        CATCH_REQUIRE(out[1] == 2);
        CATCH_REQUIRE(out[2] == -3);
        CATCH_REQUIRE(out[3] == 4);
        CATCH_REQUIRE(out[4] == -5);

        // Original should be unchanged
        CATCH_REQUIRE(in[0] == 1);
        CATCH_REQUIRE(in[1] == -2);
    }

    CATCH_SECTION("Negate - In Place") {
        std::vector<double> range{1.5, -2.5, 3.5, -4.5};

        svs::range::negate(range);

        CATCH_REQUIRE(range[0] == -1.5);
        CATCH_REQUIRE(range[1] == 2.5);
        CATCH_REQUIRE(range[2] == -3.5);
        CATCH_REQUIRE(range[3] == 4.5);
    }

    CATCH_SECTION("Sqrt - Two Ranges") {
        std::vector<double> in{4.0, 9.0, 16.0, 25.0};
        std::vector<double> out(4);

        svs::range::sqrt(in, out);

        CATCH_REQUIRE(out[0] == 2.0);
        CATCH_REQUIRE(out[1] == 3.0);
        CATCH_REQUIRE(out[2] == 4.0);
        CATCH_REQUIRE(out[3] == 5.0);

        // Original should be unchanged
        CATCH_REQUIRE(in[0] == 4.0);
        CATCH_REQUIRE(in[3] == 25.0);
    }

    CATCH_SECTION("Sqrt - In Place") {
        std::vector<float> range{1.0f, 4.0f, 9.0f, 16.0f};

        svs::range::sqrt(range);

        CATCH_REQUIRE(range[0] == 1.0f);
        CATCH_REQUIRE(range[1] == 2.0f);
        CATCH_REQUIRE(range[2] == 3.0f);
        CATCH_REQUIRE(range[3] == 4.0f);
    }

    CATCH_SECTION("Invert - Two Ranges") {
        std::vector<double> in{1.0, 2.0, 4.0, 5.0};
        std::vector<double> out(4);

        svs::range::invert(in, out);

        CATCH_REQUIRE(out[0] == 1.0);
        CATCH_REQUIRE(out[1] == 0.5);
        CATCH_REQUIRE(out[2] == 0.25);
        CATCH_REQUIRE(out[3] == 0.2);

        // Original should be unchanged
        CATCH_REQUIRE(in[0] == 1.0);
        CATCH_REQUIRE(in[1] == 2.0);
    }

    CATCH_SECTION("Invert - In Place") {
        std::vector<double> range{1.0, 2.0, 4.0, 8.0};

        svs::range::invert(range);

        CATCH_REQUIRE(range[0] == 1.0);
        CATCH_REQUIRE(range[1] == 0.5);
        CATCH_REQUIRE(range[2] == 0.25);
        CATCH_REQUIRE(range[3] == 0.125);
    }

    CATCH_SECTION("Transform with std::array") {
        std::array<int, 4> in{2, 4, 6, 8};
        std::array<int, 4> out{};

        svs::range::transform(in, out, svs::range::DivideBy<int>{2});

        CATCH_REQUIRE(out[0] == 1);
        CATCH_REQUIRE(out[1] == 2);
        CATCH_REQUIRE(out[2] == 3);
        CATCH_REQUIRE(out[3] == 4);
    }

    CATCH_SECTION("Empty Range") {
        std::vector<int> empty_in;
        std::vector<int> empty_out;

        // These should not crash on empty ranges
        svs::range::transform(empty_in, empty_out, svs::range::MulBy<int>{2});
        svs::range::negate(empty_in, empty_out);
        svs::range::negate(empty_in);

        CATCH_REQUIRE(empty_in.empty());
        CATCH_REQUIRE(empty_out.empty());
    }

    CATCH_SECTION("Chained Operations") {
        std::vector<double> data{4.0, 16.0, 64.0, 256.0};

        // First take sqrt
        svs::range::sqrt(data);
        CATCH_REQUIRE(data[0] == 2.0);
        CATCH_REQUIRE(data[1] == 4.0);
        CATCH_REQUIRE(data[2] == 8.0);
        CATCH_REQUIRE(data[3] == 16.0);

        // Then invert
        svs::range::invert(data);
        CATCH_REQUIRE(data[0] == 0.5);
        CATCH_REQUIRE(data[1] == 0.25);
        CATCH_REQUIRE(data[2] == 0.125);
        CATCH_REQUIRE(data[3] == 0.0625);

        // Then negate
        svs::range::negate(data);
        CATCH_REQUIRE(data[0] == -0.5);
        CATCH_REQUIRE(data[1] == -0.25);
        CATCH_REQUIRE(data[2] == -0.125);
        CATCH_REQUIRE(data[3] == -0.0625);
    }
}
