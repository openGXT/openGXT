// Copyright (c) cqlsh
// Licensed under the OpenGXT License. See LICENSE in the repository root.

#include "OpenGXT.HID/DeviceFinder.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cwchar>
#include <span>
#include <string_view>
#include <vector>

#include <Windows.h>
#include <cfgmgr32.h>
#include <hidsdi.h>

#include "OpenGXT.HID/DeviceFilter.hpp"
#include "OpenGXT.HID/FoundDevice.hpp"

#pragma comment(lib, "cfgmgr32.lib")
#pragma comment(lib, "hid.lib")

namespace OpenGXT::HID
{
    namespace
    {
        constexpr ULONG InitialListLength = 8192;

        bool EqualsIgnoreCase(std::wstring_view text, std::wstring_view expected)
        {
            return CompareStringOrdinal
            (
                text.data(),
                static_cast<int>(text.size()),
                expected.data(),
                static_cast<int>(expected.size()),
                TRUE
            ) == CSTR_EQUAL;
        }

        bool ReadHex(std::wstring_view digits, std::uint16_t& value)
        {
            unsigned int result = 0;

            for (const wchar_t digit : digits)
            {
                unsigned int nibble = 0;

                if (digit >= L'0' && digit <= L'9')
                {
                    nibble = static_cast<unsigned int>(digit - L'0');
                }
                else if (digit >= L'A' && digit <= L'F')
                {
                    nibble = static_cast<unsigned int>(digit - L'A' + 10);
                }
                else if (digit >= L'a' && digit <= L'f')
                {
                    nibble = static_cast<unsigned int>(digit - L'a' + 10);
                }
                else
                {
                    return false;
                }

                result = result * 16 + nibble;
            }

            value = static_cast<std::uint16_t>(result);
            return true;
        }

        bool ContainsProduct(std::span<const DeviceFilter> filters, const HIDD_ATTRIBUTES& attributes)
        {
            return std::ranges::any_of
            (
                filters,
                [&attributes](const DeviceFilter& filter)
                { return filter.vendorID == attributes.VendorID && filter.productID == attributes.ProductID; }
            );
        }
    }

    std::vector<FoundDevice> DeviceFinder::Find(std::span<const DeviceFilter> filters)
    {
        GUID interfaceClass{};
        HidD_GetHidGuid(&interfaceClass);
        std::vector<wchar_t> interfaces(InitialListLength);
        CONFIGRET result = CM_Get_Device_Interface_ListW
        (
            &interfaceClass,
            nullptr,
            interfaces.data(),
            InitialListLength,
            CM_GET_DEVICE_INTERFACE_LIST_PRESENT
        );

        while (result == CR_BUFFER_SMALL)
        {
            ULONG length = 0;
            result = CM_Get_Device_Interface_List_SizeW
            (
                &length,
                &interfaceClass,
                nullptr,
                CM_GET_DEVICE_INTERFACE_LIST_PRESENT
            );

            if (result != CR_SUCCESS)
            {
                return {};
            }

            interfaces.resize(length);
            result = CM_Get_Device_Interface_ListW
            (
                &interfaceClass,
                nullptr,
                interfaces.data(),
                length,
                CM_GET_DEVICE_INTERFACE_LIST_PRESENT
            );
        }

        if (result != CR_SUCCESS)
        {
            return {};
        }

        std::vector<FoundDevice> devices;

        for (const wchar_t* entry = interfaces.data(); *entry != L'\0'; entry += std::wcslen(entry) + 1)
        {
            const std::wstring_view path = entry;
            const std::size_t separator = path.find(L'#');
            HIDD_ATTRIBUTES attributes{.Size = sizeof(HIDD_ATTRIBUTES)};
            const bool hasIDs = separator != std::wstring_view::npos
                                && path.size() - separator > 17
                                && EqualsIgnoreCase(path.substr(separator + 1, 4), L"VID_")
                                && EqualsIgnoreCase(path.substr(separator + 9, 5), L"&PID_")
                                && ReadHex(path.substr(separator + 5, 4), attributes.VendorID)
                                && ReadHex(path.substr(separator + 14, 4), attributes.ProductID);

            if (hasIDs && !ContainsProduct(filters, attributes))
            {
                continue;
            }

            auto* const device = CreateFileW
            (
                entry,
                0,
                FILE_SHARE_READ | FILE_SHARE_WRITE,
                nullptr,
                OPEN_EXISTING,
                0,
                nullptr
            );

            if (device == INVALID_HANDLE_VALUE)
            {
                continue;
            }

            if (!hasIDs && (HidD_GetAttributes(device, &attributes) == FALSE || !ContainsProduct(filters, attributes)))
            {
                CloseHandle(device);
                continue;
            }

            PHIDP_PREPARSED_DATA preparsedData = nullptr;
            HIDP_CAPS capabilities{};
            const bool hasCapabilities = HidD_GetPreparsedData(device, &preparsedData) != FALSE
                                         && HidP_GetCaps(preparsedData, &capabilities) == HIDP_STATUS_SUCCESS;

            if (preparsedData != nullptr)
            {
                HidD_FreePreparsedData(preparsedData);
            }

            CloseHandle(device);

            if (!hasCapabilities)
            {
                continue;
            }

            for (std::size_t index = 0; index < filters.size(); ++index)
            {
                const DeviceFilter& filter = filters[index];

                if (
                    filter.vendorID == attributes.VendorID
                    && filter.productID == attributes.ProductID
                    && filter.usagePage == capabilities.UsagePage
                    && filter.usage == capabilities.Usage
                   )
                {
                    devices.push_back(FoundDevice{.path = path, .filterIndex = index});
                }
            }
        }

        return devices;
    }
}