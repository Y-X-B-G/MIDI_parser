#include <fstream>
#include <functional>
#include <concepts>
#include "event.hpp"
/*
template <typename T>
concept evenBytes = sizeof(T) % 2 == 0;
*/
//template<evenBytes T>

template<typename T>
void readBytesIntoType(std::ifstream& file, T& buffer) {
	for (int i = 0; i < sizeof(T); i++) {
		if (sizeof(T) > 1) {
			buffer <<= 8;
		}
		T newByte{0};
		file.read(reinterpret_cast<char*>(&newByte), 1);
		std::cout << "Currently reading: ";
		std::cout << std::hex << static_cast<int>(newByte) << std::endl;
		buffer |= newByte;
	}
};

template <typename T, typename P>
concept func = std::invocable<T, int>;

template<typename T, func<int> P>
void readBytesIntoTypeSubBytesInChunk(std::ifstream& file, T& buffer, P chunkFunc) {
	for (int i = 0; i < sizeof(T); i++) {
		if (sizeof(T) > 1) {
			buffer <<= 8;
		}
		T newByte{ 0 };
		file.read(reinterpret_cast<char*>(&newByte), 1);
		std::cout << "Currently reading: ";
		std::cout << std::hex << static_cast<int>(newByte) << std::endl;
		buffer |= newByte;
	}
	chunkFunc(sizeof(T)); //This is so fucking jank 
};