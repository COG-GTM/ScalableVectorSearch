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

// header under test
#include "svs/lib/boundscheck.h"

// catch2
#include "catch2/catch_test_macros.hpp"

// stl
#include <string>
#include <unordered_map>
#include <vector>

CATCH_TEST_CASE("Boundscheck", "[lib][boundscheck]") {
    CATCH_SECTION("Enable Boundschecking Trait") {
        // std::vector should have bounds checking enabled
        CATCH_REQUIRE(svs::enable_boundschecking<std::vector<int>> == true);
        CATCH_REQUIRE(svs::enable_boundschecking<std::vector<float>> == true);
        CATCH_REQUIRE(svs::enable_boundschecking<std::vector<double>> == true);

        // std::unordered_map should have bounds checking enabled
        CATCH_REQUIRE(svs::enable_boundschecking<std::unordered_map<int, int>> == true);
        CATCH_REQUIRE(svs::enable_boundschecking<std::unordered_map<std::string, float>> == true);

        // Other types should not have bounds checking enabled by default
        CATCH_REQUIRE(svs::enable_boundschecking<int> == false);
        CATCH_REQUIRE(svs::enable_boundschecking<float> == false);
        CATCH_REQUIRE(svs::enable_boundschecking<std::string> == false);
    }

    CATCH_SECTION("Getindex Vector - Non-const") {
        std::vector<int> v{10, 20, 30, 40, 50};

        // Test valid accesses
        CATCH_REQUIRE(svs::getindex(v, 0) == 10);
        CATCH_REQUIRE(svs::getindex(v, 1) == 20);
        CATCH_REQUIRE(svs::getindex(v, 2) == 30);
        CATCH_REQUIRE(svs::getindex(v, 3) == 40);
        CATCH_REQUIRE(svs::getindex(v, 4) == 50);

        // Test modification through getindex
        svs::getindex(v, 2) = 100;
        CATCH_REQUIRE(svs::getindex(v, 2) == 100);
        CATCH_REQUIRE(v[2] == 100);
    }

    CATCH_SECTION("Getindex Vector - Const") {
        const std::vector<int> v{10, 20, 30, 40, 50};

        // Test valid accesses on const vector
        CATCH_REQUIRE(svs::getindex(v, 0) == 10);
        CATCH_REQUIRE(svs::getindex(v, 1) == 20);
        CATCH_REQUIRE(svs::getindex(v, 2) == 30);
        CATCH_REQUIRE(svs::getindex(v, 3) == 40);
        CATCH_REQUIRE(svs::getindex(v, 4) == 50);
    }

    CATCH_SECTION("Getindex with Different Index Types") {
        std::vector<double> v{1.5, 2.5, 3.5, 4.5};

        // Test with size_t
        CATCH_REQUIRE(svs::getindex(v, size_t{0}) == 1.5);
        CATCH_REQUIRE(svs::getindex(v, size_t{3}) == 4.5);

        // Test with int
        CATCH_REQUIRE(svs::getindex(v, 1) == 2.5);
        CATCH_REQUIRE(svs::getindex(v, 2) == 3.5);
    }

    CATCH_SECTION("Checkbounds Constant") {
        // The checkbounds_v constant should be a compile-time constant
        constexpr bool check = svs::checkbounds_v;
        // Just verify it compiles and is a valid bool
        CATCH_REQUIRE((check == true || check == false));
    }

    CATCH_SECTION("Getindex Vector with Custom Allocator") {
        std::vector<int, std::allocator<int>> v{5, 10, 15, 20};

        CATCH_REQUIRE(svs::getindex(v, 0) == 5);
        CATCH_REQUIRE(svs::getindex(v, 3) == 20);

        // Verify enable_boundschecking works with custom allocator
        CATCH_REQUIRE(svs::enable_boundschecking<std::vector<int, std::allocator<int>>> == true);
    }

    CATCH_SECTION("Getindex Empty Container") {
        std::vector<int> empty_vec;
        std::unordered_map<int, int> empty_map;

        // Just verify that the containers are empty
        // Accessing would be undefined behavior, so we don't test that
        CATCH_REQUIRE(empty_vec.empty());
        CATCH_REQUIRE(empty_map.empty());
    }
}
