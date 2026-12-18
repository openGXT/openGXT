// Copyright (c) cqlsh
// Licensed under the OpenGXT License. See LICENSE in the repository root.

#pragma once

#include <span>
#include <vector>

#include "OpenGXT.HID/DeviceFilter.hpp"
#include "OpenGXT.HID/FoundDevice.hpp"

namespace OpenGXT::HID
{
    class DeviceFinder
    {
    public:
        static std::vector<FoundDevice> Find(std::span<const DeviceFilter> filters);
    };
}