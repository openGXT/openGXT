// Copyright (c) cqlsh
// Licensed under the OpenGXT License. See LICENSE in the repository root.

#pragma once

#include <cstdint>

namespace OpenGXT::HID
{
    struct DeviceFilter
    {
        std::uint16_t vendorID = 0;
        std::uint16_t productID = 0;
        std::uint16_t usagePage = 0;
        std::uint16_t usage = 0;
    };
}