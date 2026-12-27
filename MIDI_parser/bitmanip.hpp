#include <fstream>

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
		std::cout << std::hex << newByte << std::endl;
		buffer |= newByte;
	}
};