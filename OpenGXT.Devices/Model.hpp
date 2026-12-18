// Copyright (c) cqlsh
// Licensed under the OpenGXT License. See LICENSE in the repository root.

#pragma once

#include <string_view>

#include "OpenGXT.HID/DeviceFilter.hpp"

namespace OpenGXT::Devices
{
    struct Model
    {
        std::string_view displayName;
        OpenGXT::HID::DeviceFilter filter;
    };
}