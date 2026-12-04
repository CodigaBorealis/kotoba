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
    /**
    - Returns the operating system name on Windows.
    - @return Always returns `"Windows"`.
    */
    std::string SystemInfo::os() const{

        return "Windows";
    }
    /**
    - Returns the Windows major, minor, and build version string.
    - Queries `RtlGetVersion` from `ntdll.dll` to avoid manifest-based version lies.
    - @return Version formatted as `major.minor.build`, or an empty string on failure.
    */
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
    /**
    - Returns the native CPU architecture name on Windows.
    - @return `"x86_64"`, `"arm64"`, `"x86"`, `"arm"`, or `"unknown"`.
    */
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
    /**
    - Returns the DNS host name of the Windows computer.
    - @return UTF-8 encoded DNS host name, or an empty string on failure.
    */
    std::string SystemInfo::hostName() const{

        DWORD size = 0;

        GetComputerNameExW(ComputerNameDnsHostname, nullptr, &size);

        if(size == 0) return {};

        std::wstring buf(size, L'\0');

        if(!GetComputerNameExW(ComputerNameDnsHostname, buf.data(), &size)) return {};

        buf.resize(size);

        return wideToUtf8(buf);
    }
    /**
    - Returns the name of the user logged into the current thread on Windows.
    - @return UTF-8 encoded user name, or an empty string on failure.
    */
    std::string SystemInfo::username() const{

        DWORD size = 0;

        GetUserNameW(nullptr, &size);

        if(size == 0) return {};

        std::wstring buf(size, L'\0');

        if(!GetUserNameW(buf.data(), &size)) return {};

        if(!buf.empty() && buf.back() == L'\0') buf.pop_back();

        return wideToUtf8(buf);
    }
    /**
    - Returns the NetBIOS computer name on Windows.
    - @return UTF-8 encoded NetBIOS name, falling back to `hostName()` if unavailable.
    */
    std::string SystemInfo::computerName() const{

        DWORD size = 0;

        GetComputerNameExW(ComputerNamePhysicalNetBIOS, nullptr, &size);

        if (size == 0) return hostName();

        std::wstring buf(size, L'\0');

        if (!GetComputerNameExW(ComputerNamePhysicalNetBIOS, buf.data(), &size)) return hostName();

        buf.resize(size);

        return wideToUtf8(buf);
    }
    /**
    - Returns the active user locale name on Windows.
    - @return UTF-8 locale tag (such as `en-US`), or an empty string on failure.
    */
    std::string SystemInfo::locale() const{

        wchar_t buf[LOCALE_NAME_MAX_LENGTH]{};

        int len = GetUserDefaultLocaleName(buf, LOCALE_NAME_MAX_LENGTH);

        if (len <= 1) return {};

        return wideToUtf8(std::wstring_view(buf, static_cast<size_t>(len - 1)));
    }
    /**
    - Returns the primary language subtag from the Windows user locale.
    - @return Substring before `-` in `locale()`, or the full locale if no hyphen is present.
    */
    std::string SystemInfo::language() const{

        std::string loc = locale();

        auto pos = loc.find('-');

        return pos == std::string::npos ? loc : loc.substr(0, pos);
    }
    /**
    - Returns the active Windows time zone identifier.
    - Prefers the registry time zone key name when set, falling back to the standard name.
    - @return UTF-8 time zone name, or an empty string on failure.
    */
    std::string SystemInfo::timeZone() const{

        DYNAMIC_TIME_ZONE_INFORMATION dtzi{};

        DWORD res = GetDynamicTimeZoneInformation(&dtzi);

        if (res == TIME_ZONE_ID_INVALID) return {};

        if (dtzi.TimeZoneKeyName[0] != L'\0'){

            return wideToUtf8(dtzi.TimeZoneKeyName);
        }

        return wideToUtf8(dtzi.StandardName);
    }
    /**
    - Returns the number of logical processors in the native system on Windows.
    - @return Logical CPU count.
    */
    u64 SystemInfo::cpuCount() const{

        SYSTEM_INFO si{};

        GetNativeSystemInfo(&si);

        return static_cast<u64>(si.dwNumberOfProcessors);
    }
    /**
    - Returns total physical memory in bytes on Windows.
    - @return Total physical RAM in bytes, or `0` on failure.
    */
    u64 SystemInfo::ram() const{

        MEMORYSTATUSEX mem{};

        mem.dwLength = sizeof(mem);

        if(!GlobalMemoryStatusEx(&mem)) return 0;

        return static_cast<u64>(mem.ullTotalPhys);
    }
    /**
    - Returns available physical memory in bytes on Windows.
    - @return Available physical RAM in bytes, or `0` on failure.
    */
    u64 SystemInfo::availableRam() const{

        MEMORYSTATUSEX mem{};

        mem.dwLength = sizeof(mem);

        if(!GlobalMemoryStatusEx(&mem)) return 0;

        return static_cast<u64>(mem.ullAvailPhys);
    }
}