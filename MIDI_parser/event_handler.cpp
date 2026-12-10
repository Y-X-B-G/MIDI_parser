
#include <iostream>
#include "event.hpp"

void channelMsgHandler(std::ifstream &file, MidiChunk &chunk) {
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
	else {
		chunk.setMessage(static_cast<channelMessage>(currentByte & 0xF0));
	}

	if (currentByte >= 0xF0) {
		std::cout << "Meta event or SysEx." << std::endl;
		// FF -> meta, F0 or F7 -> SysEx, ignore message?
		return;
	}
	switch (static_cast<int>(chunk.getChannelMessage())) {
		case (static_cast<int>(channelMessage::noteOff)):
			eventTwoByte(file, chunk);
			break;
		case (static_cast<int>(channelMessage::noteOn)):
			eventTwoByte(file, chunk);
			break;
		case (static_cast<int>(channelMessage::polyKeyPressure)):
			eventTwoByte(file, chunk);
			break;
		case (static_cast<int>(channelMessage::controlChange)):
			eventTwoByte(file, chunk);
			break;
		case (static_cast<int>(channelMessage::programChange)):
			eventOneByte(file, chunk);
			break;
		case (static_cast<int>(channelMessage::channelPressure)):
			eventOneByte(file, chunk);
			break;
		case (static_cast<int>(channelMessage::pitchBend)):
			eventTwoByte(file, chunk);
			break;
	}
}
/*
void midiHeaderHandler(std::ifstream &file) {
	need to compare first 8 bytes to 4D 54 68 64  00 00 00 06 (must be EXACT match or invalid midi)
	read format bytes 00 0x (format 0-2)
	read track bytes 00 0y (num tracks, max may be 16 but need to verify)
	read ticks/quarter note bytes 00 zz
}
*/


void eventOneByte(std::ifstream& file, MidiChunk& var_name) {
	uint8_t helper; // store the read byte here, then pass into the appropriate setter functions

	var_name.subBytes(1);
	file.read(reinterpret_cast<char*>(&helper), 1);
	var_name.setData1(helper);
}

void eventTwoByte(std::ifstream& file, MidiChunk &var_name) {
	uint8_t helper; // store the read byte here, then pass into the appropriate setter functions

	var_name.subBytes(2);
	file.read(reinterpret_cast<char*>(&helper), 1);
	var_name.setData1(helper);
	file.read(reinterpret_cast<char*>(&helper), 1);
	var_name.setData2(helper);
}