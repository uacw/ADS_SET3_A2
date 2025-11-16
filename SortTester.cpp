#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <map>
#include <algorithm>
#include <iomanip>
#include <fstream>

#include "SortAlgorithms.h"
#include "ArrayGenerator.h"

class SortTester {
public:
    static double getMedianTime(std::vector<int>& arr, void (*sortFunc)(std::vector<int>&), int numRuns) {
        std::vector<long long> timings;
        for (int i = 0; i < numRuns; ++i) {
            std::vector<int> tempArr = arr;
            auto start = std::chrono::high_resolution_clock::now();
            sortFunc(tempArr);
            auto elapsed = std::chrono::high_resolution_clock::now() - start;
            timings.push_back(std::chrono::duration_cast<std::chrono::nanoseconds>(elapsed).count());
        }
        std::sort(timings.begin(), timings.end());
        return static_cast<double>(timings[numRuns / 2]) / 1e6; // в мс
    }

    static double getMedianTime(std::vector<int>& arr, void (*sortFunc)(std::vector<int>&, int), int k, int numRuns) {
        std::vector<long long> timings;
        for (int i = 0; i < numRuns; ++i) {
            std::vector<int> tempArr = arr;
            auto start = std::chrono::high_resolution_clock::now();
            sortFunc(tempArr, k);
            auto elapsed = std::chrono::high_resolution_clock::now() - start;
            timings.push_back(std::chrono::duration_cast<std::chrono::nanoseconds>(elapsed).count());
        }
        std::sort(timings.begin(), timings.end());
        return static_cast<double>(timings[numRuns / 2]) / 1e6; // в мс
    }
};

int main() {
    std::ofstream outFile("sort_timings.csv");
    if (!outFile.is_open()) {
        std::cerr << "Error: Could not open output file sort_timings.csv" << std::endl;
        return 1;
    }

    std::cout << "Starting benchmark. This will take 1-2 minutes..." << std::endl;

    outFile << std::fixed << std::setprecision(8);

    // Генерируем "мастер-массивы" нужного размера
    ArrayGenerator generator(50000, 6000);

    const int N_START = 500;
    const int N_END = 50000;
    const int N_STEP = 500;
    const int NUM_RUNS = 3;
    const std::vector<int> THRESHOLDS = {8, 16, 32, 64, 128};

    std::map<ArrayGenerator::ArrayType, std::string> typeNames = {
        {ArrayGenerator::RANDOM, "Random"},
        {ArrayGenerator::REVERSED, "Reversed"},
        {ArrayGenerator::ALMOST_SORTED, "AlmostSorted"}
    };

    outFile << "N,DataType,SortType,Threshold,Time_ms" << std::endl;

    for (auto const& [type, typeName] : typeNames) {
        for (int n = N_START; n <= N_END; n += N_STEP) {
            std::vector<int> baseArr = generator.getArray(n, type);

            double time_std = SortTester::getMedianTime(baseArr, standardMergeSort, NUM_RUNS);
            outFile << n << "," << typeName << ",Standard,0," << time_std << std::endl;

            for (int k : THRESHOLDS) {
                double time_hyb = SortTester::getMedianTime(baseArr, hybridMergeSort, k, NUM_RUNS);
                outFile << n << "," << typeName << ",Hybrid," << k << "," << time_hyb << std::endl;
            }
        }
    }

    outFile.close();

    std::cout << "Data generation complete. File 'sort_timings.csv' created." << std::endl;

    return 0;
}