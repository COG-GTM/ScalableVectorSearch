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
#include "svs/core/query_result.h"

// svs
#include "svs/lib/neighbor.h"

// catch2
#include "catch2/catch_test_macros.hpp"

// stl
#include <cstdint>

CATCH_TEST_CASE("QueryResult", "[core][query_result]") {
    CATCH_SECTION("Default Construction") {
        svs::QueryResult<size_t> result;
        CATCH_REQUIRE(result.n_queries() == 0);
        CATCH_REQUIRE(result.n_neighbors() == 0);
    }

    CATCH_SECTION("Size Construction") {
        const size_t n_queries = 10;
        const size_t n_neighbors = 5;

        svs::QueryResult<size_t> result(n_queries, n_neighbors);

        CATCH_REQUIRE(result.n_queries() == n_queries);
        CATCH_REQUIRE(result.n_neighbors() == n_neighbors);
    }

    CATCH_SECTION("Index Access - Non-const") {
        svs::QueryResult<size_t> result(3, 2);

        // Set indices
        result.index(0, 0) = 10;
        result.index(0, 1) = 20;
        result.index(1, 0) = 30;
        result.index(1, 1) = 40;
        result.index(2, 0) = 50;
        result.index(2, 1) = 60;

        // Verify indices
        CATCH_REQUIRE(result.index(0, 0) == 10);
        CATCH_REQUIRE(result.index(0, 1) == 20);
        CATCH_REQUIRE(result.index(1, 0) == 30);
        CATCH_REQUIRE(result.index(1, 1) == 40);
        CATCH_REQUIRE(result.index(2, 0) == 50);
        CATCH_REQUIRE(result.index(2, 1) == 60);
    }

    CATCH_SECTION("Index Access - Const") {
        svs::QueryResult<size_t> result(2, 2);
        result.index(0, 0) = 100;
        result.index(0, 1) = 200;
        result.index(1, 0) = 300;
        result.index(1, 1) = 400;

        const auto& const_result = result;
        CATCH_REQUIRE(const_result.index(0, 0) == 100);
        CATCH_REQUIRE(const_result.index(0, 1) == 200);
        CATCH_REQUIRE(const_result.index(1, 0) == 300);
        CATCH_REQUIRE(const_result.index(1, 1) == 400);
    }

    CATCH_SECTION("Distance Access - Non-const") {
        svs::QueryResult<size_t> result(2, 3);

        // Set distances
        result.distance(0, 0) = 1.0f;
        result.distance(0, 1) = 2.0f;
        result.distance(0, 2) = 3.0f;
        result.distance(1, 0) = 4.0f;
        result.distance(1, 1) = 5.0f;
        result.distance(1, 2) = 6.0f;

        // Verify distances
        CATCH_REQUIRE(result.distance(0, 0) == 1.0f);
        CATCH_REQUIRE(result.distance(0, 1) == 2.0f);
        CATCH_REQUIRE(result.distance(0, 2) == 3.0f);
        CATCH_REQUIRE(result.distance(1, 0) == 4.0f);
        CATCH_REQUIRE(result.distance(1, 1) == 5.0f);
        CATCH_REQUIRE(result.distance(1, 2) == 6.0f);
    }

    CATCH_SECTION("Distance Access - Const") {
        svs::QueryResult<size_t> result(2, 2);
        result.distance(0, 0) = 0.5f;
        result.distance(0, 1) = 1.5f;
        result.distance(1, 0) = 2.5f;
        result.distance(1, 1) = 3.5f;

        const auto& const_result = result;
        CATCH_REQUIRE(const_result.distance(0, 0) == 0.5f);
        CATCH_REQUIRE(const_result.distance(0, 1) == 1.5f);
        CATCH_REQUIRE(const_result.distance(1, 0) == 2.5f);
        CATCH_REQUIRE(const_result.distance(1, 1) == 3.5f);
    }

    CATCH_SECTION("Indices Container Access") {
        svs::QueryResult<size_t> result(2, 2);
        result.index(0, 0) = 1;
        result.index(0, 1) = 2;
        result.index(1, 0) = 3;
        result.index(1, 1) = 4;

        // Non-const access
        auto& indices = result.indices();
        CATCH_REQUIRE(indices.at(0, 0) == 1);
        CATCH_REQUIRE(indices.at(0, 1) == 2);
        CATCH_REQUIRE(indices.at(1, 0) == 3);
        CATCH_REQUIRE(indices.at(1, 1) == 4);

        // Const access
        const auto& const_result = result;
        const auto& const_indices = const_result.indices();
        CATCH_REQUIRE(const_indices.at(0, 0) == 1);
        CATCH_REQUIRE(const_indices.at(1, 1) == 4);
    }

    CATCH_SECTION("Distances Container Access") {
        svs::QueryResult<size_t> result(2, 2);
        result.distance(0, 0) = 0.1f;
        result.distance(0, 1) = 0.2f;
        result.distance(1, 0) = 0.3f;
        result.distance(1, 1) = 0.4f;

        // Non-const access
        auto& distances = result.distances();
        CATCH_REQUIRE(distances.at(0, 0) == 0.1f);
        CATCH_REQUIRE(distances.at(0, 1) == 0.2f);
        CATCH_REQUIRE(distances.at(1, 0) == 0.3f);
        CATCH_REQUIRE(distances.at(1, 1) == 0.4f);

        // Const access
        const auto& const_result = result;
        const auto& const_distances = const_result.distances();
        CATCH_REQUIRE(const_distances.at(0, 0) == 0.1f);
        CATCH_REQUIRE(const_distances.at(1, 1) == 0.4f);
    }

    CATCH_SECTION("Set from Neighbor") {
        svs::QueryResult<size_t> result(2, 2);

        svs::Neighbor<size_t> n1{100, 1.5f};
        svs::Neighbor<size_t> n2{200, 2.5f};
        svs::Neighbor<size_t> n3{300, 3.5f};
        svs::Neighbor<size_t> n4{400, 4.5f};

        result.set(n1, 0, 0);
        result.set(n2, 0, 1);
        result.set(n3, 1, 0);
        result.set(n4, 1, 1);

        CATCH_REQUIRE(result.index(0, 0) == 100);
        CATCH_REQUIRE(result.distance(0, 0) == 1.5f);
        CATCH_REQUIRE(result.index(0, 1) == 200);
        CATCH_REQUIRE(result.distance(0, 1) == 2.5f);
        CATCH_REQUIRE(result.index(1, 0) == 300);
        CATCH_REQUIRE(result.distance(1, 0) == 3.5f);
        CATCH_REQUIRE(result.index(1, 1) == 400);
        CATCH_REQUIRE(result.distance(1, 1) == 4.5f);
    }

    CATCH_SECTION("View") {
        svs::QueryResult<size_t> result(3, 2);

        // Set some values
        result.index(0, 0) = 10;
        result.index(1, 1) = 20;
        result.distance(0, 0) = 1.0f;
        result.distance(1, 1) = 2.0f;

        // Get a view
        auto view = result.view();

        // View should have same dimensions
        CATCH_REQUIRE(view.n_queries() == result.n_queries());
        CATCH_REQUIRE(view.n_neighbors() == result.n_neighbors());

        // View should see the same data
        CATCH_REQUIRE(view.index(0, 0) == 10);
        CATCH_REQUIRE(view.index(1, 1) == 20);
        CATCH_REQUIRE(view.distance(0, 0) == 1.0f);
        CATCH_REQUIRE(view.distance(1, 1) == 2.0f);

        // Modifying through view should modify original
        view.index(2, 0) = 30;
        view.distance(2, 0) = 3.0f;
        CATCH_REQUIRE(result.index(2, 0) == 30);
        CATCH_REQUIRE(result.distance(2, 0) == 3.0f);
    }

    CATCH_SECTION("Different Index Types") {
        // Test with uint32_t
        {
            svs::QueryResult<uint32_t> result(2, 2);
            result.index(0, 0) = 100u;
            result.index(1, 1) = 200u;
            CATCH_REQUIRE(result.index(0, 0) == 100u);
            CATCH_REQUIRE(result.index(1, 1) == 200u);
        }

        // Test with uint64_t
        {
            svs::QueryResult<uint64_t> result(2, 2);
            result.index(0, 0) = 1000000000ULL;
            result.index(1, 1) = 2000000000ULL;
            CATCH_REQUIRE(result.index(0, 0) == 1000000000ULL);
            CATCH_REQUIRE(result.index(1, 1) == 2000000000ULL);
        }

        // Test with int32_t
        {
            svs::QueryResult<int32_t> result(2, 2);
            result.index(0, 0) = -100;
            result.index(1, 1) = 200;
            CATCH_REQUIRE(result.index(0, 0) == -100);
            CATCH_REQUIRE(result.index(1, 1) == 200);
        }
    }

    CATCH_SECTION("Large Result") {
        const size_t n_queries = 100;
        const size_t n_neighbors = 50;

        svs::QueryResult<size_t> result(n_queries, n_neighbors);

        CATCH_REQUIRE(result.n_queries() == n_queries);
        CATCH_REQUIRE(result.n_neighbors() == n_neighbors);

        // Fill with data
        for (size_t q = 0; q < n_queries; ++q) {
            for (size_t n = 0; n < n_neighbors; ++n) {
                result.index(q, n) = q * n_neighbors + n;
                result.distance(q, n) = static_cast<float>(q + n) * 0.1f;
            }
        }

        // Verify data
        for (size_t q = 0; q < n_queries; ++q) {
            for (size_t n = 0; n < n_neighbors; ++n) {
                CATCH_REQUIRE(result.index(q, n) == q * n_neighbors + n);
                CATCH_REQUIRE(result.distance(q, n) == static_cast<float>(q + n) * 0.1f);
            }
        }
    }

    CATCH_SECTION("Single Query Single Neighbor") {
        svs::QueryResult<size_t> result(1, 1);

        CATCH_REQUIRE(result.n_queries() == 1);
        CATCH_REQUIRE(result.n_neighbors() == 1);

        result.index(0, 0) = 42;
        result.distance(0, 0) = 0.42f;

        CATCH_REQUIRE(result.index(0, 0) == 42);
        CATCH_REQUIRE(result.distance(0, 0) == 0.42f);
    }
}
