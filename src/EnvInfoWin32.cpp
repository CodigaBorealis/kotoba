#include "Kotoba/Core/Types.hpp"
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include "Kotoba/Systems/Platform/EnvInfo.hpp"
#include <windows.h>
#include <shlobj.h>
#include <filesystem>
#include <string>
#include <string_view>

namespace Kotoba {

    namespace{

        std::string wideToUtf8(std::wstring_view wstr){

            if(wstr.empty()) return {};

            const int len = WideCharToMultiByte(CP_UTF8, 0, wstr.data(), static_cast<int>(wstr.size()), nullptr, 0, nullptr, nullptr);

            if (len <= 0) return {};

            std::string out(static_cast<usize>(len), '\0');

            WideCharToMultiByte(CP_UTF8, 0, wstr.data(), static_cast<int>(wstr.size()),out.data(), len, nullptr, nullptr);

            return out;
        }

        std::wstring utf8ToWide(std::string_view string){

            if(string.empty()) return {};

            const int len = MultiByteToWideChar(CP_UTF8, 0, string.data(), static_cast<int>(string.size()), nullptr, 0);

            if (len <= 0) return {};

            std::wstring out(static_cast<size_t>(len), L'\0');

            MultiByteToWideChar(CP_UTF8, 0, string.data(), static_cast<int>(string.size()),out.data(), len);

            return out;
        }

        std::string knownFolderUtf8(REFKNOWNFOLDERID folderId){

            PWSTR rawPath = nullptr;

            if(FAILED(SHGetKnownFolderPath(folderId, KF_FLAG_DEFAULT, nullptr, &rawPath)) || !rawPath) return {};
            
            std::string result = wideToUtf8(rawPath);

            CoTaskMemFree(rawPath);
            
            return result;
        }

    }

    std::string EnvInfo::homeDirectory() const{

        return knownFolderUtf8(FOLDERID_Profile);
    }

    std::string EnvInfo::documentsDirectory() const{

        return knownFolderUtf8(FOLDERID_Documents);
    }

    std::string EnvInfo::desktopDirectory() const{

        return knownFolderUtf8(FOLDERID_Desktop);
    }

    std::string EnvInfo::applicationDataDirectory() const{

        return knownFolderUtf8(FOLDERID_RoamingAppData);
    }

    std::string EnvInfo::applicationConfigDirectory() const{

        return knownFolderUtf8(FOLDERID_LocalAppData);
    }

    std::string EnvInfo::temporaryDirectory() const{

        wchar_t buf[MAX_PATH]{};

        const DWORD len = GetTempPathW(MAX_PATH, buf);

        if(len == 0 || len >= MAX_PATH) return {};

        std::filesystem::path p(std::wstring_view(buf, len));

        return wideToUtf8(p.lexically_normal().wstring());
    }

    std::string EnvInfo::executableDirectory() const{

        std::wstring buf(MAX_PATH, L'\0');

        while(true){

            const DWORD copied = GetModuleFileNameW(nullptr, buf.data(), static_cast<DWORD>(buf.size()));

            if(copied == 0) return {};

            if(copied < buf.size()){

                buf.resize(copied);
                break;
            }

            buf.resize(buf.size() * 2);
        }

        std::filesystem::path exePath(buf);

        return wideToUtf8(exePath.parent_path().wstring());
    }

    std::string EnvInfo::getEnvironmentVariable(std::string_view name) const{

        const std::wstring wname = utf8ToWide(name);

        if(wname.empty()) return {};

        const DWORD needed = GetEnvironmentVariableW(wname.c_str(), nullptr, 0);

        if(needed == 0) return {};

        std::wstring buf(needed, L'\0');

        const DWORD written = GetEnvironmentVariableW(wname.c_str(), buf.data(), needed);

        if(written == 0 || written >= needed) return {};

        buf.resize(written);
        
        return wideToUtf8(buf);
    }

}