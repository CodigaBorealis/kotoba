#pragma once
#include "Kotoba/Core/Concepts.hpp"
#include "Kotoba/Core/ErrorCode.hpp"
#include "Kotoba/Core/Exception.hpp"
#include <any>
#include <type_traits>
#include <unordered_map>
#include <string>
#include <string_view>
#include <optional>
namespace Kotoba{

    /*
    Stores and retrieves shared data across scenes by string key
    Accepts only values that satisfy the PrimitiveData concept
    Uses type erasure internally so arbitrary PrimitiveData types can coexist
    */

    class SharedData{

        public:

        void setAny(std::string key, std::any value){

            if(key.empty()) throw Kotoba::InitializationException("Global variables must have a name", ErrorCode::InvalidArgument);

            if(!value.has_value()) return;

            data[std::move(key)] = std::move(value);
        }

        template<PrimitiveData T>

        /*
        @param key The identifier used to store or overwrite the entry
        @param value The PrimitiveData value to store in the container
        Normalizes cvref qualifiers before storing the moved value
        */
        
        void set(std::string key, T value){

            if(key.empty()) throw Kotoba::InitializationException("Global variables must have a name", ErrorCode::InvalidArgument);

            using CleanT = std::remove_cvref_t<T>;

            data[std::move(key)] = CleanT{std::move(value)};
        }

        /*
        @param key The identifier to look up in the container
        Checks whether an entry with the given key exists and holds type T
        Returns true if found with a matching type, false otherwise
        */

        template<PrimitiveData T>

        [[nodiscard]] bool has(std::string_view key) const{

            using CleanT = std::remove_cvref_t<T>;

            auto it = data.find(std::string{key});

            if(it == data.end()) return false;

            return std::any_cast<std::remove_cvref_t<T>>(&it->second) != nullptr;
        }

        /*
        @param key The identifier to look up in the container
        Provides mutable access to the stored value of type T
        Returns a pointer to the stored value, or nullptr if missing or mismatched in type
        */

        template<PrimitiveData T>

        [[nodiscard]] T* getPtr(std::string_view key){

            using CleanT = std::remove_cvref_t<T>;

            auto it = data.find(std::string{key});

            if(it == data.end()) return nullptr;

            return std::any_cast<CleanT>(&it->second);

        }

        /*
        @param key The identifier to look up in the container
        Provides read-only access to the stored value of type T
        Returns a pointer to the stored value, or nullptr if missing or mismatched in type
        */

        template<PrimitiveData T>

        [[nodiscard]] const T* getPtr(std::string_view key) const{

            using CleanT = std::remove_cvref_t<T>;

            auto it = data.find(std::string{key});

            if(it == data.end()) return nullptr;

            return std::any_cast<const CleanT>(&it->second);
        }

        /*
        @param key The identifier to look up in the container
        Returns a copy of the stored value wrapped in std::optional
        Returns std::nullopt if the key does not exist or its stored type differs from T
        */

        template<PrimitiveData T>

        [[nodiscard]] std::optional<T>getCopy(std::string_view key){

            const T* ptr = getPtr<T>(key);

            if(!ptr) return std::nullopt;

            return *ptr;
        }

        /*
        @param key The identifier of the entry to remove
        Removes the entry associated with key if present
        Returns true if an entry was erased, false otherwise
        */

        bool erase(std::string_view key){

            return data.erase(std::string{key}) > 0;
        }

        /*
        Removes all stored entries from the container
        */

        void clear(){

            data.clear();
        }

        usize size() const{

            return data.size();
        }

        const std::unordered_map<std::string, std::any>& entries() const{

            return data;
        }

        private:

        std::unordered_map<std::string, std::any> data{};
    };
}