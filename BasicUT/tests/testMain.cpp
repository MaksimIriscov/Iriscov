#include <iostream>
#include <vector>
#include <functional>
#include <string>
#include <cmath>

#include "../src/Converter.h"
#include "../src/MassConverter.h"

class ISomeInterface
{
    public:
        ~ISomeInterface() = default;
        virtual void Method() = 0;
};

class CInterface : public ISomeInterface
{
    public:
        CInterface() = default;

        void Method() override
        {
             // OK
        };
};

struct STestCase
{
    std::string name;
    std::function<int()> func;
};

class CFixture
{
public:
    void AddTest(std::string testName, std::function<int()> test)
    {
        m_tests.push_back({std::move(testName), std::move(test)});
    }

    void Run() 
    {
        std::cout << "Running " << m_tests.size() << " tests..." << std::endl;

        for (size_t i = 0; i < m_tests.size(); ++i)
        {
            try
            {
                const auto result = m_tests[i].func();
                if (result == 0)
                {
                    m_passed++;
                    std::cout << "[PASS] " << m_tests[i].name << std::endl;
                }
                else
                {
                    m_failed++;
                    std::cout << "[FAIL] " << m_tests[i].name << ": " << result << std::endl;
                }
            }
            catch (const std::exception& e)
            {
                m_failed++;
                std::cout << "[FAIL] " << m_tests[i].name << ": " << e.what() << std::endl;
            }
        }

        std::cout << "Results: " << m_passed << " passed, " << m_failed << " failed\n";
    }

    int GetFailedCount() const
    {
        return m_failed;
    }

private:
    std::vector<STestCase> m_tests;
    int m_passed = 0;
    int m_failed = 0;
};

bool IsClose(double a, double b, double eps = 1e-6)
{
    return std::fabs(a - b) < eps;
}

// --- Тесты NConverter (длина) ---

int TestNegativeInput()
{
    try
    {
        NConverter::Convert(-1.0, NConverter::EConversionType::MillimeterToMeter);
    }
    catch (const std::invalid_argument&)
    {
        return 0;
    }

    return 1;
}

int TestUnsupportedConversionType()
{
    try
    {
        NConverter::Convert(12., NConverter::EConversionType::UnsupportedConversion);
    }
    catch (const std::invalid_argument&)
    {
        return 0;
    }

    return 1;
}

int TestMillimeterToMeter()
{
    if (!IsClose(NConverter::Convert(0.0, NConverter::EConversionType::MillimeterToMeter), 0.0)) return 1;
    if (!IsClose(NConverter::Convert(1500.0, NConverter::EConversionType::MillimeterToMeter), 1.5)) return 1;
    return 0;
}

int TestCentimeterToMeter()
{
    if (!IsClose(NConverter::Convert(0.0, NConverter::EConversionType::CentimeterToMeter), 0.0)) return 1;
    if (!IsClose(NConverter::Convert(150.0, NConverter::EConversionType::CentimeterToMeter), 1.5)) return 1;
    return 0;
}

int TestDecimeterToMeter()
{
    if (!IsClose(NConverter::Convert(0.0, NConverter::EConversionType::DecimeterToMeter), 0.0)) return 1;
    if (!IsClose(NConverter::Convert(15.0, NConverter::EConversionType::DecimeterToMeter), 1.5)) return 1;
    return 0;
}

int TestMeterToKilometer()
{
    if (!IsClose(NConverter::Convert(0.0, NConverter::EConversionType::MeterToKilometer), 0.0)) return 1;
    if (!IsClose(NConverter::Convert(1500.0, NConverter::EConversionType::MeterToKilometer), 1.5)) return 1;
    return 0;
}

// --- Тесты NMassConverter (масса - Вариант 1) ---

int TestMassNegativeInput()
{
    try
    {
        NMassConverter::Convert(-5.0, NMassConverter::EMassConversionType::GramToKilogram);
    }
    catch (const std::invalid_argument&)
    {
        return 0;
    }

    return 1;
}

int TestMassUnsupportedConversionType()
{
    try
    {
        NMassConverter::Convert(10.0, NMassConverter::EMassConversionType::UnsupportedConversion);
    }
    catch (const std::invalid_argument&)
    {
        return 0;
    }

    return 1;
}

int TestMassZeroInput()
{
    if (!IsClose(NMassConverter::Convert(0.0, NMassConverter::EMassConversionType::MilligramToGram), 0.0)) return 1;
    if (!IsClose(NMassConverter::Convert(0.0, NMassConverter::EMassConversionType::GramToKilogram), 0.0)) return 1;
    if (!IsClose(NMassConverter::Convert(0.0, NMassConverter::EMassConversionType::KilogramToTon), 0.0)) return 1;
    if (!IsClose(NMassConverter::Convert(0.0, NMassConverter::EMassConversionType::TonToKilogram), 0.0)) return 1;
    if (!IsClose(NMassConverter::Convert(0.0, NMassConverter::EMassConversionType::PoundToKilogram), 0.0)) return 1;
    return 0;
}

int TestMilligramToGram()
{
    if (!IsClose(NMassConverter::Convert(2500.0, NMassConverter::EMassConversionType::MilligramToGram), 2.5)) return 1;
    return 0;
}

int TestGramToKilogram()
{
    if (!IsClose(NMassConverter::Convert(1500.0, NMassConverter::EMassConversionType::GramToKilogram), 1.5)) return 1;
    return 0;
}

int TestKilogramToTon()
{
    if (!IsClose(NMassConverter::Convert(2500.0, NMassConverter::EMassConversionType::KilogramToTon), 2.5)) return 1;
    return 0;
}

int TestTonToKilogram()
{
    if (!IsClose(NMassConverter::Convert(3.5, NMassConverter::EMassConversionType::TonToKilogram), 3500.0)) return 1;
    return 0;
}

int TestPoundToKilogram()
{
    if (!IsClose(NMassConverter::Convert(1.0, NMassConverter::EMassConversionType::PoundToKilogram), 0.45359237)) return 1;
    if (!IsClose(NMassConverter::Convert(10.0, NMassConverter::EMassConversionType::PoundToKilogram), 4.5359237)) return 1;
    return 0;
}

int main()
{
    CInterface i;
    CFixture f;

    // Тесты длины
    f.AddTest("TestNegativeInput", TestNegativeInput);
    f.AddTest("TestUnsupportedConversionType", TestUnsupportedConversionType);
    f.AddTest("TestMillimeterToMeter", TestMillimeterToMeter);
    f.AddTest("TestCentimeterToMeter", TestCentimeterToMeter);
    f.AddTest("TestDecimeterToMeter", TestDecimeterToMeter);
    f.AddTest("TestMeterToKilometer", TestMeterToKilometer);

    // Тесты массы
    f.AddTest("TestMassNegativeInput", TestMassNegativeInput);
    f.AddTest("TestMassUnsupportedConversionType", TestMassUnsupportedConversionType);
    f.AddTest("TestMassZeroInput", TestMassZeroInput);
    f.AddTest("TestMilligramToGram", TestMilligramToGram);
    f.AddTest("TestGramToKilogram", TestGramToKilogram);
    f.AddTest("TestKilogramToTon", TestKilogramToTon);
    f.AddTest("TestTonToKilogram", TestTonToKilogram);
    f.AddTest("TestPoundToKilogram", TestPoundToKilogram);

    f.Run();

    if (f.GetFailedCount() > 0)
    {
        std::cout << "Some tests failed." << std::endl;
        return 1;
    }
    return 0;
}
