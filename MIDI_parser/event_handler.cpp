
#include <iostream>
#include "event.hpp"
#include "handler.hpp"


void channelMsgHandler(std::ifstream& file, MidiChunk& chunk) {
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

	chunk.setMessage(currentByte & 0xF0);

	if (currentByte >= 0xF0) {
		std::cout << "Meta event or SysEx." << std::endl;
		// FF -> meta, F0 or F7 -> SysEx, ignore message?
		return;
	}
	switch (currentByte & 0xF0) {
		case (static_cast<int>(channelMessage::noteOff)):
			break;
		case (static_cast<int>(channelMessage::noteOn)):
			break;
		case (static_cast<int>(channelMessage::polyKeyPressure)):
			break;
		case (static_cast<int>(channelMessage::controlChange)):
			break;
		case (static_cast<int>(channelMessage::programChange)):
			break;
		case (static_cast<int>(channelMessage::channelPressure)):
			break;
		case (static_cast<int>(channelMessage::pitchBend)):
			break;
	}
}

void eventNoteOn(std::ifstream& file, MidiChunk &var_name) {
	uint8_t helper; // store the read byte here, then pass into the appropriate setter functions

	var_name.setBytes(2);
	// var_name.setMessage(channelMessage "Note On");
	file.read(reinterpret_cast<char*>(&helper), 1);
	var_name.setData1(helper);
	file.read(reinterpret_cast<char*>(&helper), 1);
	var_name.setData2(helper);
}

void eventNoteOff(std::ifstream& file, MidiChunk& var_name) {
	uint8_t helper; // store the read byte here, then pass into the appropriate setter functions

	var_name.setBytes(2);
	// var_name.setMessage(channelMessage "Note Off");
	file.read(reinterpret_cast<char*>(&helper), 1);
	var_name.setData1(helper);
	file.read(reinterpret_cast<char*>(&helper), 1);
	var_name.setData2(helper);
}
