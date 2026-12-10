#pragma once

#include <windows.h>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

class TaskbarWidgetManager final
{
public:
    static constexpr UINT LayoutMessage = WM_APP + 5;
    static constexpr UINT InputMessage = WM_APP + 6;
    static constexpr UINT_PTR LayoutTimer = 100;
    enum class Input { ToggleMixer, Menu, MiddleClick, Volume, Device, CaptureMute, CaptureVolume };

    ~TaskbarWidgetManager();
    void Initialize(HWND host);
    void SetEnabled(bool enabled);
    void RequestStop();
    bool IsStopped();
    void Stop();
    void Reset();
    void RecheckLayout();
    void SetTheme(bool light, COLORREF activityColor)
    {
        m_light = light;
        m_activityColor = activityColor;
    }
    bool ApplyLayout();
    void Update(bool available, unsigned volume, bool muted, bool headphones, bool showNumber, bool zeroWhenMuted,
        std::wstring const& tooltip);
    void SetOutputPeak(unsigned peak);
    void UpdateCapture(bool visible, unsigned volume, bool muted, bool inUse, std::wstring const& tooltip);
    bool TryGetRect(RECT& rect) const;

private:
    struct Placement
    {
        HWND taskbar;
        RECT bar;
        RECT slot;
        UINT dpi;
        ULONGLONG measuredAt;
        RECT pendingCloserSlot{};
        bool provisional{};
    };

    struct Widget
    {
        TaskbarWidgetManager* manager;
        HWND taskbar;
        HWND window{};
        HWND tooltip{};
        RECT slot{};
        RECT taskbarBounds{};
        ULONGLONG lastPlacement{};
        UINT dpi{};
        enum class Hover { None, Output, Capture };
        Hover hover{};
        bool light{};
        COLORREF activityColor{};
        bool provisional{};
        int wheelRemainder{};
        int deviceWheelRemainder{};
        int captureWheelRemainder{};

        bool HasCaptureSlot() const;
        bool HitCapture(int x) const;

        ~Widget();
        bool Paint() const;
        void UpdateTooltip() const;
    };

    static LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam);
    void Measure(std::stop_token stop);

    HWND m_host{};
    HWND m_primaryTaskbar{};
    RECT m_primaryTray{};
    std::vector<RECT> m_primaryCompanions;
    std::mutex m_mutex;
    std::condition_variable_any m_wake;
    std::jthread m_worker;
    std::vector<Placement> m_placements;
    std::vector<HWND> m_taskbarsWithoutSpace;
    ULONGLONG m_measuredAt{};
    unsigned m_layoutRevision{};
    bool m_layoutCheckRequested{};
    bool m_enabled{};
    bool m_light{};
    COLORREF m_activityColor{};
    bool m_available{};
    bool m_muted{};
    bool m_showNumber{true};
    bool m_headphones{};
    bool m_zeroWhenMuted{};
    unsigned m_volume{};
    unsigned m_outputPeak{};
    std::wstring m_tooltip;
    bool m_showCapture{};
    unsigned m_captureVolume{};
    bool m_captureMuted{};
    bool m_captureInUse{};
    std::wstring m_captureTooltip;
    std::vector<std::unique_ptr<Widget>> m_widgets;
};
