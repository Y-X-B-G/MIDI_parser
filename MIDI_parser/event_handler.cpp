
#include "event.hpp"
#include "handler.hpp"
#include <iostream>

void channelMsgHandler(std::ifstream& file, uint8_t &statusByte) {
	/*
	@params
		std::ifstream file - A MIDI filesteam with a tick byte ready to read
	*/
	uint8_t currentByte;
	file.read(reinterpret_cast<char*>(&currentByte), 1);

	if (currentByte < 0x80) {
		std::cout << "Running Status Detected." << std::endl;
		// handler called will need to be passed statusByte NOT currentByte
		return;
	}

	statusByte = currentByte;

	if (currentByte >= 0xF0) {
		std::cout << "Meta event or SysEx." << std::endl;
		// FF -> meta, F0 or F7 -> SysEx, ignore message?
		return;
	}
	switch (currentByte & 0xF0) {
		case (noteOff):
			break;
		case (noteOn):
			break;
		case (polyKeyPressure):
			break;
		case (controlChange):
			break;
		case (programChange):
			break;
		case (channelPressure):
			break;
		case (pitchBend):
			break;
	}
}

void eventNoteOn(MidiChunk &var_name) {

}

void eventNoteOff() {

}
