#include "Kotoba/Core/Types.hpp"
#include "Kotoba/Systems/Platform/SystemInfo.hpp"
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <string_view>

namespace Kotoba{

   namespace{

        std::string wideToUtf8(std::wstring_view wstr){

            if (wstr.empty()) return {};

            int len = WideCharToMultiByte(CP_UTF8, 0, wstr.data(), static_cast<int>(wstr.size()), nullptr, 0, nullptr, nullptr);

            if(len <= 0) return {};

            std::string out(static_cast<usize>(len), '\0');

            WideCharToMultiByte(CP_UTF8, 0, wstr.data(), static_cast<int>(wstr.size()), out.data(), len, nullptr, nullptr);

            return out;
        }

    } 

    std::string SystemInfo::os() const{

        return "Windows";
    }

    std::string SystemInfo::osVersion() const{

        using RtlGetVersionFn = LONG(WINAPI*)(PRTL_OSVERSIONINFOW);

        HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");

        if(ntdll){

            auto fn = reinterpret_cast<RtlGetVersionFn>(GetProcAddress(ntdll, "RtlGetVersion"));

            if(fn){

                RTL_OSVERSIONINFOW info{};
                
                info.dwOSVersionInfoSize = sizeof(info);

                if(fn(&info) == 0){

                    return std::to_string(info.dwMajorVersion) + "." + std::to_string(info.dwMinorVersion) + "." + std::to_string(info.dwBuildNumber);
                }
            }
        }

        return {};
    }

    std::string SystemInfo::cpuArquitecture() const{

        SYSTEM_INFO si{};

        GetNativeSystemInfo(&si);

        switch (si.wProcessorArchitecture){

            case PROCESSOR_ARCHITECTURE_AMD64: return "x86_64";
            case PROCESSOR_ARCHITECTURE_ARM64: return "arm64";
            case PROCESSOR_ARCHITECTURE_INTEL: return "x86";
            case PROCESSOR_ARCHITECTURE_ARM: return "arm";
            default: return "unknown";
        }
    }

    std::string SystemInfo::hostName() const{

        DWORD size = 0;

        GetComputerNameExW(ComputerNameDnsHostname, nullptr, &size);

        if(size == 0) return {};

        std::wstring buf(size, L'\0');

        if(!GetComputerNameExW(ComputerNameDnsHostname, buf.data(), &size)) return {};

        buf.resize(size);

        return wideToUtf8(buf);
    }

    std::string SystemInfo::username() const{

        DWORD size = 0;

        GetUserNameW(nullptr, &size);

        if(size == 0) return {};

        std::wstring buf(size, L'\0');

        if(!GetUserNameW(buf.data(), &size)) return {};

        if(!buf.empty() && buf.back() == L'\0') buf.pop_back();

        return wideToUtf8(buf);
    }

    std::string SystemInfo::computerName() const{

        DWORD size = 0;

        GetComputerNameExW(ComputerNamePhysicalNetBIOS, nullptr, &size);

        if (size == 0) return hostName();

        std::wstring buf(size, L'\0');

        if (!GetComputerNameExW(ComputerNamePhysicalNetBIOS, buf.data(), &size)) return hostName();

        buf.resize(size);

        return wideToUtf8(buf);
    }

    std::string SystemInfo::locale() const{

        wchar_t buf[LOCALE_NAME_MAX_LENGTH]{};

        int len = GetUserDefaultLocaleName(buf, LOCALE_NAME_MAX_LENGTH);

        if (len <= 1) return {};

        return wideToUtf8(std::wstring_view(buf, static_cast<size_t>(len - 1)));
    }

    std::string SystemInfo::language() const{

        std::string loc = locale();

        auto pos = loc.find('-');

        return pos == std::string::npos ? loc : loc.substr(0, pos);
    }

    std::string SystemInfo::timeZone() const{

        DYNAMIC_TIME_ZONE_INFORMATION dtzi{};

        DWORD res = GetDynamicTimeZoneInformation(&dtzi);

        if (res == TIME_ZONE_ID_INVALID) return {};

        if (dtzi.TimeZoneKeyName[0] != L'\0'){

            return wideToUtf8(dtzi.TimeZoneKeyName);
        }

        return wideToUtf8(dtzi.StandardName);
    }

    u64 SystemInfo::cpuCount() const{

        SYSTEM_INFO si{};

        GetNativeSystemInfo(&si);

        return static_cast<u64>(si.dwNumberOfProcessors);
    }

    u64 SystemInfo::ram() const{

        MEMORYSTATUSEX mem{};

        mem.dwLength = sizeof(mem);

        if(!GlobalMemoryStatusEx(&mem)) return 0;

        return static_cast<u64>(mem.ullTotalPhys);
    }

    u64 SystemInfo::availableRam() const{

        MEMORYSTATUSEX mem{};

        mem.dwLength = sizeof(mem);

        if(!GlobalMemoryStatusEx(&mem)) return 0;

        return static_cast<u64>(mem.ullAvailPhys);
    }
}