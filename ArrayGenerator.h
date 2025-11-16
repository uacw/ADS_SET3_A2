#pragma once
#include <vector>
#include <random>
#include <algorithm>
#include <numeric>
#include <cmath>    // <--- Добавил
#include <chrono> // <--- Добавил

class ArrayGenerator {
public:
    enum ArrayType { RANDOM, REVERSED, ALMOST_SORTED };

    ArrayGenerator(int maxSize = 100000, int randMax = 6000)
        : seed(std::chrono::system_clock::now().time_since_epoch().count()),
          gen(seed),
          dis(0, randMax) {

        masterRandom.resize(maxSize);
        for (int i = 0; i < maxSize; ++i) {
            masterRandom[i] = dis(gen);
        }

        masterReversed.resize(maxSize);
        std::iota(masterReversed.begin(), masterReversed.end(), 0);
        std::reverse(masterReversed.begin(), masterReversed.end());

        masterAlmostSorted.resize(maxSize);
        std::iota(masterAlmostSorted.begin(), masterAlmostSorted.end(), 0);

        int numSwaps = static_cast<int>(std::log2(maxSize) * 10);
        std::uniform_int_distribution<> swapDis(0, maxSize - 1);
        for (int i = 0; i < numSwaps; ++i) {
            std::swap(masterAlmostSorted[swapDis(gen)], masterAlmostSorted[swapDis(gen)]);
        }
    }

    std::vector<int> getArray(int size, ArrayType type) {
        std::vector<int> result;
        const std::vector<int>* source = nullptr;

        switch (type) {
            case RANDOM:        source = &masterRandom;        break;
            case REVERSED:      source = &masterReversed;      break;
            case ALMOST_SORTED: source = &masterAlmostSorted; break;
        }

        if (source) {
            result.assign(source->begin(), source->begin() + size);
        }
        return result;
    }

private:
    unsigned seed;
    std::mt19937 gen;
    std::uniform_int_distribution<> dis;

    std::vector<int> masterRandom;
    std::vector<int> masterReversed;
    std::vector<int> masterAlmostSorted;
};