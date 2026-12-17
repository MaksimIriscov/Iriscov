#pragma once

#include <chrono>
#include <string>

namespace NBenchmark
{

class CTimer
{
public:
    explicit CTimer(const std::string& label = "");
    ~CTimer();

private:
    std::string m_label;
    std::chrono::steady_clock::time_point m_startTime;
};

}
