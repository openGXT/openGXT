// Copyright (c) cqlsh
// Licensed under the OpenGXT License. See LICENSE in the repository root.

#pragma once

#include <vector>

#include "OpenGXT.Devices/ConnectedDevice.hpp"

namespace OpenGXT::Devices
{
    class Scanner
    {
    public:
        static std::vector<ConnectedDevice> Scan();
    };
}