#include "SystemStats.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include <algorithm>
#include <cstdint>

namespace
{
    std::uint64_t FileTimeToU64(const FILETIME& value)
    {
        ULARGE_INTEGER result{};
        result.LowPart = value.dwLowDateTime;
        result.HighPart = value.dwHighDateTime;
        return result.QuadPart;
    }
}

const SystemSnapshot& SystemStats::update()
{
    const std::uint64_t now = GetTickCount64();

    if (now - lastUpdateMs_ < 500)
    {
        return snapshot_;
    }

    lastUpdateMs_ = now;

    FILETIME idleTime{};
    FILETIME kernelTime{};
    FILETIME userTime{};

    if (GetSystemTimes(
            &idleTime,
            &kernelTime,
            &userTime))
    {
        const std::uint64_t idle =
            FileTimeToU64(idleTime);
        const std::uint64_t kernel =
            FileTimeToU64(kernelTime);
        const std::uint64_t user =
            FileTimeToU64(userTime);

        if (hasPreviousCpuSample_)
        {
            const std::uint64_t idleDelta =
                idle - previousIdle_;
            const std::uint64_t kernelDelta =
                kernel - previousKernel_;
            const std::uint64_t userDelta =
                user - previousUser_;
            const std::uint64_t totalDelta =
                kernelDelta + userDelta;

            if (totalDelta > 0)
            {
                const double busy =
                    1.0 -
                    static_cast<double>(idleDelta) /
                    static_cast<double>(totalDelta);

                snapshot_.cpuPercent =
                    std::clamp(
                        busy * 100.0,
                        0.0,
                        100.0);
            }
        }

        previousIdle_ = idle;
        previousKernel_ = kernel;
        previousUser_ = user;
        hasPreviousCpuSample_ = true;
    }

    MEMORYSTATUSEX memory{};
    memory.dwLength = sizeof(memory);

    if (GlobalMemoryStatusEx(&memory))
    {
        snapshot_.memoryPercent =
            static_cast<double>(memory.dwMemoryLoad);
    }

    SYSTEM_POWER_STATUS power{};

    if (GetSystemPowerStatus(&power) &&
        power.BatteryLifePercent != 255)
    {
        snapshot_.batteryPercent =
            static_cast<int>(power.BatteryLifePercent);

        snapshot_.charging =
            power.ACLineStatus == 1;
    }
    else
    {
        snapshot_.batteryPercent = -1;
        snapshot_.charging = false;
    }

    return snapshot_;
}
