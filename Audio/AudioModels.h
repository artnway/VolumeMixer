#pragma once

#include <algorithm>
#include <chrono>
#include <cmath>

struct AudioSessionModel
{
    std::wstring instanceId;
    std::wstring appId;
    std::wstring executablePath;
    std::wstring displayName;
    unsigned volume{ 0 };
    bool muted{ false };
};

struct AudioDeviceModel
{
    std::wstring id;
    std::wstring name;
    std::wstring iconPath;
    bool isDefault{ false };
    bool headphones{};
    bool microphone{};
    bool operator==(AudioDeviceModel const&) const = default;
};

struct AudioMeterLevels
{
    float source{};
    float output{};
};

struct AudioPeakModel
{
    std::wstring appId;
    AudioMeterLevels levels;
};

namespace AudioMeter
{
    inline float Decay(std::chrono::steady_clock::time_point sampledAt, std::chrono::steady_clock::time_point previous)
    {
        using Milliseconds = std::chrono::duration<float, std::milli>;
        auto const elapsed = previous.time_since_epoch().count() == 0 ? Milliseconds{20} : Milliseconds{sampledAt - previous};
        return std::pow(0.72f, elapsed.count() / 40.0f);
    }

    inline float Smooth(float displayed, float peak, float decay)
    {
        auto const value = std::max(std::clamp(peak, 0.0f, 1.0f), displayed * decay);
        return value < 0.005f ? 0.0f : value;
    }
}

struct AudioPeakSnapshot
{
    std::wstring deviceId;
    std::chrono::steady_clock::time_point sampledAt;
    float masterPeak{};
    std::vector<AudioPeakModel> sessions;
};

struct MasterVolumeState
{
    bool deviceAvailable{ false };
    unsigned masterVolume{ 0 };
    bool masterMuted{ false };
    uint64_t masterWrite{};
};

struct CaptureState
{
    std::wstring deviceId;
    std::vector<AudioDeviceModel> devices;
    unsigned volume{};
    bool available{};
    bool muted{};
    bool inUse{};
    bool operator==(CaptureState const&) const = default;
};

struct AudioSnapshot : MasterVolumeState
{
    std::wstring deviceId;
    std::wstring deviceName;
    std::wstring deviceIconPath;
    HRESULT deviceSwitchResult{ S_OK };
    std::vector<AudioDeviceModel> devices;
    std::vector<AudioSessionModel> sessions;
};
