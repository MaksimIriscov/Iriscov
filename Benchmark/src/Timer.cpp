#include <iostream>

#include "Timer.h"

namespace NBenchmark
{

CTimer::CTimer(const std::string& label) :
    m_label(label),
    m_startTime(std::chrono::steady_clock::now())
{
}

CTimer::~CTimer()
{
    const auto endTime = std::chrono::steady_clock::now();
    const auto duration = std::chrono::duration_cast<std::chrono::microseconds>(endTime - m_startTime).count();

    if (!m_label.empty())
    {
        std::cout << m_label << ": " << duration << " microseconds" << std::endl;
    }
    else
    {
        std::cout << "Duration: " << duration << " microseconds" << std::endl;
    }
}

}
