#pragma once

#include <vector>
#include <initializer_list>
#include "Core/Utilities/CoreMacros.h"
#include "Core/Aliases/Types.h"


namespace Mint::Core
{
    template<typename T>
    class TArray
    {
        public:

            using iterator = std::vector<T>::iterator;
            using const_iterator = std::vector<T>::const_iterator;

            TArray() = default;
            TArray(std::initializer_list<T> InList): m_InternalVector(InList) {}
            TArray(const TArray<T>& InOtherArray)
            {
                m_InternalVector = InOtherArray.m_InternalVector;
            }
            TArray(TArray<T>&& InOtherArray) noexcept
                { m_InternalVector = std::move(InOtherArray.m_InternalVector); }


            TArray<T>& operator=(const TArray<T>& InOtherArray)
            {
                if (this != &InOtherArray)
                {
                    m_InternalVector = std::move(InOtherArray.m_InternalVector);
                }
                return *this;
            }

            TArray<T>& operator=(TArray<T>&& InOtherArray) noexcept
            {
                if (this != &InOtherArray)
                {
                    m_InternalVector = std::move(InOtherArray.m_InternalVector);
                }
                return *this;
            }


            NO_DISCARD constexpr T& Back() noexcept
            {
                return m_InternalVector.back();
            }

            NO_DISCARD constexpr const T& Back() const noexcept
            {
                return m_InternalVector.back();
            }

            NO_DISCARD constexpr T& Front() noexcept
            {
                return m_InternalVector.front();
            }

            NO_DISCARD constexpr const T& Front() const noexcept
            {
                return m_InternalVector.front();
            }

            NO_DISCARD constexpr T& At(int32 InIndex)
            {
                return m_InternalVector.at(InIndex);
            }

            NO_DISCARD constexpr const T& At(int32 InIndex) const
            {
                return m_InternalVector.at(InIndex);
            }

            NO_DISCARD constexpr T& operator[](int32 InIndex) noexcept
            {
                return m_InternalVector[InIndex];
            }

            NO_DISCARD constexpr const T& operator[](int32 InIndex) const noexcept
            {
                return m_InternalVector[InIndex];
            }

            NO_DISCARD constexpr bool IsEmpty() const noexcept
            {
                return m_InternalVector.empty();
            }

            constexpr void Empty() noexcept
            {
                m_InternalVector.clear();
            }

            NO_DISCARD constexpr size_t Num() const noexcept
            {
                return m_InternalVector.size();
            }

            constexpr void Reserve(int32 InNewSize)
            {
                m_InternalVector.reserve(InNewSize);
            }

            constexpr void Add(const T& InElement)
            {
                m_InternalVector.push_back(InElement);
            }

            constexpr void Add(T&& InElement)
            {
                m_InternalVector.push_back(std::forward<T>(InElement));
            }

            constexpr void Add(const TArray<T>& InOtherArray)
            {
                m_InternalVector.insert(end(), InOtherArray.begin(),InOtherArray.end());
            }

            template<typename... Args>
            constexpr void EmplaceBack(Args&&... InArgs)
            {
                m_InternalVector.emplace_back(std::forward<Args>(InArgs)...);
            }


            constexpr std::vector<T>::iterator begin() noexcept
            {
                return m_InternalVector.begin();
            }

            constexpr std::vector<T>::const_iterator begin() const noexcept
            {
                return m_InternalVector.begin();
            }

            constexpr std::vector<T>::iterator end() noexcept
            {
                return m_InternalVector.end();
            }

            constexpr std::vector<T>::const_iterator end() const noexcept
            {
                return m_InternalVector.end();
            }

            constexpr void RemoveAt(int32 InIndexToRemove)
            {
                ASSERT_RETURN(InIndexToRemove >= 0 && InIndexToRemove < Num())
                m_InternalVector.erase(m_InternalVector.begin() + InIndexToRemove);
            }

            constexpr void PopBack() noexcept
            {
                m_InternalVector.pop_back();
            }

            constexpr void SwapToBackAndPop(int32 InIndexToRemoveAt)
            {
                std::swap(m_InternalVector[InIndexToRemoveAt], m_InternalVector.back());
                PopBack();
            }

            constexpr void AddZeroed(int32 InSize)
            {
                m_InternalVector.resize(Num() + InSize);
            }

            NO_DISCARD constexpr size_t GetDataSizeInBytes() const
            {
                return Num() * sizeof(T);
            }

        private:

            std::vector<T> m_InternalVector;
    };
}
