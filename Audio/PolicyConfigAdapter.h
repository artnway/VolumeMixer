#pragma once

#include <mmdeviceapi.h>

class PolicyConfigAdapter final
{
public:
    static HRESULT SetDefaultDevice(IMMDeviceEnumerator& devices, EDataFlow flow, std::wstring const& deviceId, unsigned roles);
};
