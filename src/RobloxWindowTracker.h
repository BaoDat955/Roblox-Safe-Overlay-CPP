#pragma once

struct RobloxClientArea
{
    int x = 0;
    int y = 0;
    int width = 0;
    int height = 0;
    void* nativeHandle = nullptr;

    bool valid() const
    {
        return nativeHandle != nullptr &&
               width > 0 &&
               height > 0;
    }
};

class RobloxWindowTracker
{
public:
    bool refresh();
    const RobloxClientArea& area() const { return area_; }

private:
    RobloxClientArea area_{};
};
