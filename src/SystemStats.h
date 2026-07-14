#pragma once

#include <cstdint>

struct SystemSnapshot
{
    double cpuPercent = 0.0;
    double memoryPercent = 0.0;
    int batteryPercent = -1;
    bool charging = false;
};

class SystemStats
{
public:
    const SystemSnapshot& update();

private:
    SystemSnapshot snapshot_{};
    std::uint64_t previousIdle_ = 0;
    std::uint64_t previousKernel_ = 0;
    std::uint64_t previousUser_ = 0;
    std::uint64_t lastUpdateMs_ = 0;
    bool hasPreviousCpuSample_ = false;
};
