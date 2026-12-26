/*
#include "bitmanip.hpp"

template <typename T>
concept evenBytes = sizeof(T) % 2 == 0;

template<evenBytes T>
void readBytesIntoType(std::ifstream& file, T& buffer) {
	for (int i = 0; i++; i < sizeof(T)) {
		buffer <<= 16;
		T newByte;
		file.read(reinterpret_cast<char*>(newByte), 1);
		buffer |= newByte;
	}
};
*/