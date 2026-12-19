#include <fstream>

template <typename T>
concept evenBytes = sizeof(T) % 2 == 0;

template<evenBytes T>
void readBytesIntoType(std::ifstream& file, T& buffer) {
	for (int i = 0; i < sizeof(T); i++) {
		buffer <<= 8;
		T newByte{0};
		file.read(reinterpret_cast<char*>(&newByte), 1);
		buffer |= newByte;
	}
};