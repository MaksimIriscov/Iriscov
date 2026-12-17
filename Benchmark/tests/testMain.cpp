#include <algorithm>
#include <chrono>
#include <functional>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <vector>

#include "../src/Sorting.h"
#include "../src/Timer.h"

std::vector<int> GenerateIntVector(size_t size, int minVal, int maxVal)
{
    std::mt19937 gen(42);
    std::uniform_int_distribution<> dist(minVal, maxVal);

    std::vector<int> result(size);
    for (auto& val : result)
    {
        val = dist(gen);
    }

    return result;
}

std::vector<double> GenerateDoubleVector(size_t size, double minVal, double maxVal)
{
    std::mt19937 gen(42);
    std::uniform_real_distribution<> dist(minVal, maxVal);

    std::vector<double> result(size);
    for (auto& val : result)
    {
        val = dist(gen);
    }

    return result;
}

std::vector<std::string> GenerateStringVector(size_t size, int minStringSize, int maxStringSize)
{
    std::mt19937 gen(42);
    std::uniform_int_distribution<> len_dist(minStringSize, maxStringSize);
    std::uniform_int_distribution<> char_dist(97, 122);

    std::vector<std::string> result(size);
    for (auto& str : result)
    {
        size_t len = len_dist(gen);
        str.resize(len);
        for (auto& c : str)
        {
            c = static_cast<char>(char_dist(gen));
        }
    }

    return result;
}

std::vector<int> GenerateSortedVector(size_t size)
{
    std::vector<int> result(size);
    std::iota(result.begin(), result.end(), 0);
    return result;
}

std::vector<int> GenerateReversedVector(size_t size)
{
    std::vector<int> result(size);
    for (size_t i = 0; i < size; ++i)
    {
        result[i] = static_cast<int>(size - i);
    }
    return result;
}

std::vector<int> GenerateAlmostSortedVector(size_t size)
{
    auto result = GenerateSortedVector(size);
    if (size < 2)
    {
        return result;
    }

    std::mt19937 gen(42);
    std::uniform_int_distribution<size_t> dist(0, size - 1);
    size_t swapsCount = std::max<size_t>(1, size / 100); // ~1% случайных пар

    for (size_t k = 0; k < swapsCount; ++k)
    {
        size_t i = dist(gen);
        size_t j = dist(gen);
        std::swap(result[i], result[j]);
    }
    return result;
}

class CTestCase
{
public:
    explicit CTestCase(const std::string& name, std::function<int()> test) :
        m_name(name),
        m_test(std::move(test))
    {
    }

    const std::string& GetName() const
    {
        return m_name;
    }

    int operator()() const
    {
        return m_test();
    }

private:
    const std::string m_name;
    const std::function<int()> m_test;
};

class CFixture
{
public:
    void AddTest(const CTestCase& test)
    {
        m_tests.emplace_back(std::move(test));
    }

    void Run()
    {
        std::cout << "Running " << m_tests.size() << " tests..." << std::endl;

        for (const auto& test : m_tests)
        {
            try
            {
                std::cout << "--------------------------------" << std::endl;
                std::cout << "Test " << test.GetName() << std::endl;
                std::cout << "--------------------------------" << std::endl;
                const auto result = test();
                if (result == 0)
                {
                    m_passed++;
                    std::cout << "[PASS] Test " << test.GetName() << std::endl;
                }
                else
                {
                    m_failed++;
                    std::cout << "[FAIL] Test " << test.GetName() << ": " << result << std::endl;
                }
            }
            catch (const std::exception& e)
            {
                m_failed++;
                std::cout << "[FAIL] Test " << test.GetName() << ": " << e.what() << std::endl;
            }
        }

        std::cout << "Results: " << m_passed << " passed, " << m_failed << " failed\n";
    }

    int GetFailedCount() const
    {
        return m_failed;
    }

private:
    std::vector<CTestCase> m_tests;
    int m_passed = 0;
    int m_failed = 0;
};

template<typename T>
int CheckAllAlgorithmsOnVector(const std::vector<T>& baseVec)
{
    {
        auto vec = baseVec;
        NBenchmark::CTimer timer("BubbleSortClassic");
        NBenchmark::BubbleSortClassic(vec);
        if (!std::is_sorted(vec.begin(), vec.end())) return 1;
    }
    {
        auto vec = baseVec;
        NBenchmark::CTimer timer("BubbleSortOptimized");
        NBenchmark::BubbleSortOptimized(vec);
        if (!std::is_sorted(vec.begin(), vec.end())) return 2;
    }
    {
        auto vec = baseVec;
        NBenchmark::CTimer timer("InsertionSort");
        NBenchmark::InsertionSort(vec);
        if (!std::is_sorted(vec.begin(), vec.end())) return 3;
    }
    {
        auto vec = baseVec;
        NBenchmark::CTimer timer("SelectionSort");
        NBenchmark::SelectionSort(vec);
        if (!std::is_sorted(vec.begin(), vec.end())) return 4;
    }
    {
        auto vec = baseVec;
        NBenchmark::CTimer timer("StdSort");
        NBenchmark::StdSort(vec);
        if (!std::is_sorted(vec.begin(), vec.end())) return 5;
    }
    return 0;
}

int SortIntVector(size_t size, int minVal, int maxVal)
{
    const auto baseVec = GenerateIntVector(size, minVal, maxVal);
    return CheckAllAlgorithmsOnVector(baseVec);
}

int TestEdgeCases()
{
    if (CheckAllAlgorithmsOnVector(std::vector<int>{}) != 0) return 1;
    if (CheckAllAlgorithmsOnVector(std::vector<int>{42}) != 0) return 2;
    if (CheckAllAlgorithmsOnVector(std::vector<int>{99, -5}) != 0) return 3;
    return 0;
}

int TestDoubleVector()
{
    const auto baseVec = GenerateDoubleVector(1000, -1000.0, 1000.0);
    return CheckAllAlgorithmsOnVector(baseVec);
}

int TestStringVector()
{
    const auto baseVec = GenerateStringVector(1000, 5, 20);
    return CheckAllAlgorithmsOnVector(baseVec);
}

template<typename SortFunc>
long long MeasureMinMicroseconds(const std::vector<int>& baseVec, SortFunc func, NBenchmark::SSortStats& outStats, int repeats = 5)
{
    long long minTime = -1;
    for (int r = 0; r < repeats; ++r)
    {
        auto vec = baseVec;
        NBenchmark::SSortStats stats;
        const auto start = std::chrono::steady_clock::now();
        func(vec, &stats);
        const auto end = std::chrono::steady_clock::now();

        if (!std::is_sorted(vec.begin(), vec.end()))
        {
            return -1;
        }

        const auto elapsed = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        if (minTime == -1 || elapsed < minTime)
        {
            minTime = elapsed;
        }
        if (r == 0)
        {
            outStats = stats;
        }
    }
    return minTime;
}

int TestVariant1Benchmark()
{
    const std::vector<size_t> sizes = {1000, 2000, 4000, 8000};
    const std::vector<std::string> dataTypes = {"Random", "Sorted", "Reversed", "AlmostSorted"};

    std::cout << "\n=== VARIANT 1 BENCHMARK TABLE (min of 5 runs, microseconds) ===\n";
    std::cout << std::left
              << std::setw(14) << "DataType"
              << std::setw(8)  << "Size"
              << std::setw(22) << "Algorithm"
              << std::setw(12) << "Time(us)"
              << std::setw(15) << "Comparisons"
              << std::setw(15) << "Swaps" << "\n";
    std::cout << std::string(86, '-') << "\n";

    for (const auto& dtype : dataTypes)
    {
        for (size_t n : sizes)
        {
            std::vector<int> baseVec;
            if (dtype == "Random") baseVec = GenerateIntVector(n, 0, 100000);
            else if (dtype == "Sorted") baseVec = GenerateSortedVector(n);
            else if (dtype == "Reversed") baseVec = GenerateReversedVector(n);
            else baseVec = GenerateAlmostSortedVector(n);

            auto runAndPrint = [&](const std::string& algoName, auto sortFn) -> bool {
                NBenchmark::SSortStats stats;
                long long t = MeasureMinMicroseconds(baseVec, sortFn, stats, 5);
                if (t < 0) return false;
                std::cout << std::left
                          << std::setw(14) << dtype
                          << std::setw(8)  << n
                          << std::setw(22) << algoName
                          << std::setw(12) << t
                          << std::setw(15) << stats.comparisons
                          << std::setw(15) << stats.swaps << "\n";
                return true;
            };

            if (!runAndPrint("BubbleSortClassic", NBenchmark::BubbleSortClassic<int>)) return 1;
            if (!runAndPrint("BubbleSortOptimized", NBenchmark::BubbleSortOptimized<int>)) return 2;
            if (!runAndPrint("InsertionSort", NBenchmark::InsertionSort<int>)) return 3;
            if (!runAndPrint("SelectionSort", NBenchmark::SelectionSort<int>)) return 4;
            if (!runAndPrint("StdSort", NBenchmark::StdSort<int>)) return 5;
            std::cout << std::string(86, '-') << "\n";
        }
    }

    return 0;
}

int main()
{
    CFixture f;

    f.AddTest(CTestCase("EdgeCases (0, 1, 2 elements)", TestEdgeCases));
    f.AddTest(CTestCase("IntVector (size: 1000, minVal: 0, maxVal: 1000)", []() { return SortIntVector(1000, 0, 1000); }));
    f.AddTest(CTestCase("DoubleVector (size: 1000)", TestDoubleVector));
    f.AddTest(CTestCase("StringVector (size: 1000)", TestStringVector));
    f.AddTest(CTestCase("Variant1_QuadraticSortsBenchmark", TestVariant1Benchmark));

    f.Run();

    if (f.GetFailedCount() > 0)
    {
        return 1;
    }

    return 0;
}
