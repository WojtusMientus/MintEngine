#pragma once

#include <unordered_map>
#include <unordered_set>
#include <stack>
#include <queue>


namespace Mint::Core
{
    template<typename T, typename V>
    using TMap = std::unordered_map<T, V>;

    template<typename T, typename Hasher = std::hash<T>, typename KeyEqual = std::equal_to<T>>
    using TSet = std::unordered_set<T, Hasher, KeyEqual>;

    template<typename T>
    using TStack = std::stack<T>;

    template<typename T>
    using TQueue = std::queue<T>;
}
