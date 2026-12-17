#pragma once

#include <algorithm>
#include <cstdint>
#include <utility>
#include <vector>

namespace NBenchmark
{

struct SSortStats
{
    uint64_t comparisons = 0;
    uint64_t swaps = 0;
};

template<typename T>
void BubbleSortClassic(std::vector<T>& arr, SSortStats* stats = nullptr)
{
    const size_t n = arr.size();
    if (n < 2)
    {
        return;
    }

    for (size_t i = 0; i < n - 1; ++i)
    {
        for (size_t j = 0; j < n - 1; ++j)
        {
            if (stats) stats->comparisons++;
            if (arr[j] > arr[j + 1])
            {
                std::swap(arr[j], arr[j + 1]);
                if (stats) stats->swaps++;
            }
        }
    }
}

template<typename T>
void BubbleSortOptimized(std::vector<T>& arr, SSortStats* stats = nullptr)
{
    const size_t n = arr.size();
    if (n < 2)
    {
        return;
    }

    for (size_t i = 0; i < n - 1; ++i)
    {
        bool swapped = false;
        for (size_t j = 0; j < n - 1 - i; ++j)
        {
            if (stats) stats->comparisons++;
            if (arr[j] > arr[j + 1])
            {
                std::swap(arr[j], arr[j + 1]);
                if (stats) stats->swaps++;
                swapped = true;
            }
        }
        if (!swapped)
        {
            break;
        }
    }
}

template<typename T>
void InsertionSort(std::vector<T>& arr, SSortStats* stats = nullptr)
{
    const size_t n = arr.size();
    if (n < 2)
    {
        return;
    }

    for (size_t i = 1; i < n; ++i)
    {
        T key = std::move(arr[i]);
        size_t j = i;
        while (j > 0)
        {
            if (stats) stats->comparisons++;
            if (arr[j - 1] > key)
            {
                arr[j] = std::move(arr[j - 1]);
                if (stats) stats->swaps++;
                --j;
            }
            else
            {
                break;
            }
        }
        arr[j] = std::move(key);
    }
}

template<typename T>
void SelectionSort(std::vector<T>& arr, SSortStats* stats = nullptr)
{
    const size_t n = arr.size();
    if (n < 2)
    {
        return;
    }

    for (size_t i = 0; i < n - 1; ++i)
    {
        size_t minIdx = i;
        for (size_t j = i + 1; j < n; ++j)
        {
            if (stats) stats->comparisons++;
            if (arr[j] < arr[minIdx])
            {
                minIdx = j;
            }
        }
        if (minIdx != i)
        {
            std::swap(arr[i], arr[minIdx]);
            if (stats) stats->swaps++;
        }
    }
}

template<typename T>
void StdSort(std::vector<T>& arr, SSortStats* stats = nullptr)
{
    if (!stats)
    {
        std::sort(arr.begin(), arr.end());
    }
    else
    {
        std::sort(arr.begin(), arr.end(), [stats](const T& a, const T& b) {
            stats->comparisons++;
            return a < b;
        });
    }
}

}
