
#include "event.hpp"
#include <iostream>

void channelMsgHandler(std::ifstream& file) {
	/*
	@params
		std::ifstream file - A MIDI filesteam with a tick byte ready to read
	*/
	uint8_t currentByte;
	file.read(reinterpret_cast<char*>(&currentByte), 1);

	if (currentByte < 0x80) {
		std::cout << "Running Status Detected." << std::endl;
		return;
	}
	switch (currentByte & 0xF0) {
	case (80 & 0xF0):
		// code block
		break;
	default:
		// code block
	}
}