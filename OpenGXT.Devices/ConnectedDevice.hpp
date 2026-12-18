// Copyright (c) cqlsh
// Licensed under the OpenGXT License. See LICENSE in the repository root.

#pragma once

#include <filesystem>

#include "OpenGXT.Devices/Model.hpp"

namespace OpenGXT::Devices
{
    struct ConnectedDevice
    {
        const Model* model = nullptr;
        std::filesystem::path path;
    };
}