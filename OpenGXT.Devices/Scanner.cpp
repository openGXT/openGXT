// Copyright (c) cqlsh
// Licensed under the OpenGXT License. See LICENSE in the repository root.

#include "OpenGXT.Devices/Scanner.hpp"

#include <array>
#include <cstddef>
#include <utility>
#include <vector>

#include "OpenGXT.Devices/ConnectedDevice.hpp"
#include "OpenGXT.Devices/SupportedModels.hpp"
#include "OpenGXT.HID/DeviceFilter.hpp"
#include "OpenGXT.HID/DeviceFinder.hpp"
#include "OpenGXT.HID/FoundDevice.hpp"

namespace OpenGXT::Devices
{
    namespace
    {
        constexpr auto Filters = []
        {
            std::array<OpenGXT::HID::DeviceFilter, SupportedModels.size()> filters{};

            for (std::size_t index = 0; index < SupportedModels.size(); ++index)
            {
                filters[index] = SupportedModels[index].filter;
            }

            return filters;
        }();
    }

    std::vector<ConnectedDevice> Scanner::Scan()
    {
        std::vector<OpenGXT::HID::FoundDevice> foundDevices = OpenGXT::HID::DeviceFinder::Find(Filters);
        std::vector<ConnectedDevice> devices;
        devices.reserve(foundDevices.size());

        for (OpenGXT::HID::FoundDevice& device : foundDevices)
        {
            devices.push_back
            (
                ConnectedDevice{.model = &SupportedModels[device.filterIndex], .path = std::move(device.path)}
            );
        }

        return devices;
    }
}