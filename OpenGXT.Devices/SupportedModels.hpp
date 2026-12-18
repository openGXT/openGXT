// Copyright (c) cqlsh
// Licensed under the OpenGXT License. See LICENSE in the repository root.

#pragma once

#include <array>

#include "OpenGXT.Devices/Model.hpp"

namespace OpenGXT::Devices
{
    inline constexpr std::array<Model, 1> SupportedModels
    {
        Model
        {
            .displayName = "GXT 929 HELOX",
            .filter = {.vendorID = 0x145F, .productID = 0x0326, .usagePage = 0xFFB5, .usage = 1}
        }
    };
}