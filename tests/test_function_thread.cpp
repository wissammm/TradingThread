#include "../include/stock.hpp"
#include <cassert>
#include <iostream>
#include <cmath>
#include <chrono>
#include <vector>
#include <random>

std::vector<double> generateLargeVector(size_t size) {
    std::vector<double> vec(size);
    for (size_t i = 0; i < size; ++i) {
        vec[i] = static_cast<double>(i % 100);  // simple values
    }
    return vec;
}

void benchmark_threads() {
    const size_t size = 1000000;
    auto data = generateLargeVector(size);
    FunctionThread<double> ft;

    std::vector<int> thread_counts = {1, 2, 4, 8};

    for (int num_threads : thread_counts) {
        auto start = std::chrono::high_resolution_clock::now();
        auto result = ft.process_inplace(data, num_threads);
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> duration = end - start;
        std::cout << "Threads: " << num_threads << ", Time: " << duration.count() << " seconds\n";
        assert(result.size() == size);
        assert(std::abs(result[0] - 0.0) < 1e-9);  // 0*0=0
        assert(std::abs(result[1] - 1.0) < 1e-9);  // 1*1=1
    }
}

void test_option_calculator() {
    OptionCalculator calc;
    std::vector<double> options = {1.0, 2.0, 3.0, 4.0};
    auto result = calc.calculateOptions(options, 2);
    std::vector<double> expected = {1.0, 4.0, 9.0, 16.0};
    assert(result.size() == expected.size());
    for (size_t i = 0; i < result.size(); ++i) {
        assert(std::abs(result[i] - expected[i]) < 1e-9);
    }
    std::cout << "test_option_calculator passed\n";
}

void test_function_thread_direct() {
    FunctionThread<double> ft;
    std::vector<double> input = {5.0, 6.0};
    auto result = ft.process_inplace(input, 1);
    std::vector<double> expected = {25.0, 36.0};
    assert(result.size() == expected.size());
    for (size_t i = 0; i < result.size(); ++i) {
        assert(std::abs(result[i] - expected[i]) < 1e-9);
    }
    std::cout << "test_function_thread_direct passed\n";
}

int main() {
    test_option_calculator();
    test_function_thread_direct();
    benchmark_threads();
    std::cout << "All tests okay\n";
    return 0;
}