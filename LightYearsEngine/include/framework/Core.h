#ifndef ENGINE_CORE_H
#define ENGINE_CORE_H

#include "../../pch.h"

/**/
namespace ly
{
	// Aliases for smart pointers

	template<typename T>
	using Unique = std::unique_ptr<T>;

	template<typename T>
	using Shared = std::shared_ptr<T>;

	template<typename T>
	using Weak = std::weak_ptr<T>;

	// Custom aliases for data structures

	template<typename T>
	using List = std::vector<T>;

	template<typename T>
	using Set = std::unordered_set<T>;

	template<typename KeyType, typename ValueType, typename Predicate = std::less<KeyType>>
	using Map = std::map<KeyType, ValueType, Predicate>;

	template<typename KeyType, typename ValueType, typename Hasher = std::hash<KeyType>>
	using Dictionary = std::unordered_map<KeyType, ValueType, Hasher>;

// MACROS
#define LOG(M, ...) printf(M "\n", ##__VA_ARGS__)

}
#endif