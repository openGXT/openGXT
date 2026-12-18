// Copyright (c) cqlsh
// Licensed under the OpenGXT License. See LICENSE in the repository root.

#pragma once

#include <cstddef>
#include <filesystem>

namespace OpenGXT::HID
{
    struct FoundDevice
    {
        std::filesystem::path path;
        std::size_t filterIndex = 0;
    };
}