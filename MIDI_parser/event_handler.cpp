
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
			eventNoteOn(file, chunk);
			break;
		case (static_cast<int>(channelMessage::noteOn)):
			eventNoteOff(file, chunk);
			break;
		case (static_cast<int>(channelMessage::polyKeyPressure)):
			eventPolyKeyPres(file, chunk);
			break;
		case (static_cast<int>(channelMessage::controlChange)):
			eventControlChange(file, chunk);
			break;
		case (static_cast<int>(channelMessage::programChange)):
			eventProgChange(file, chunk);
			break;
		case (static_cast<int>(channelMessage::channelPressure)):
			eventChannelPressure(file, chunk);
			break;
		case (static_cast<int>(channelMessage::pitchBend)):
			eventPitchBend(file, chunk);
			break;
	}
}

void eventNoteOn(std::ifstream& file, MidiChunk &var_name) {
	uint8_t helper; // store the read byte here, then pass into the appropriate setter functions

	var_name.subBytes(2);
	// var_name.setMessage(channelMessage "Note On");
	file.read(reinterpret_cast<char*>(&helper), 1);
	var_name.setData1(helper);
	file.read(reinterpret_cast<char*>(&helper), 1);
	var_name.setData2(helper);
}

void eventNoteOff(std::ifstream& file, MidiChunk& var_name) {
	uint8_t helper; // store the read byte here, then pass into the appropriate setter functions

	var_name.subBytes(2);
	// var_name.setMessage(channelMessage "Note Off");
	file.read(reinterpret_cast<char*>(&helper), 1);
	var_name.setData1(helper);
	file.read(reinterpret_cast<char*>(&helper), 1);
	var_name.setData2(helper);
}

void eventPolyKeyPres(std::ifstream& file, MidiChunk& var_name) {
	uint8_t helper; // store the read byte here, then pass into the appropriate setter functions

	var_name.subBytes(2);
	// var_name.setMessage(channelMessage "Polyphonic Key Pressure");
	file.read(reinterpret_cast<char*>(&helper), 1);
	var_name.setData1(helper);
	file.read(reinterpret_cast<char*>(&helper), 1);
	var_name.setData2(helper);
}

void eventControlChange(std::ifstream& file, MidiChunk& var_name) {
	uint8_t helper; // store the read byte here, then pass into the appropriate setter functions

	var_name.subBytes(2);
	// var_name.setMessage(channelMessage "Control Change");
	file.read(reinterpret_cast<char*>(&helper), 1);
	var_name.setData1(helper);
	file.read(reinterpret_cast<char*>(&helper), 1);
	var_name.setData2(helper);
}

void eventProgChange(std::ifstream& file, MidiChunk& var_name) {
	uint8_t helper; // store the read byte here, then pass into the appropriate setter functions

	var_name.subBytes(2);
	// var_name.setMessage(channelMessage "Program Change");
	file.read(reinterpret_cast<char*>(&helper), 1);
	var_name.setData1(helper);
	// no 2nd databyte, how to handle?
}

void eventChannelPressure(std::ifstream& file, MidiChunk& var_name) {
	uint8_t helper; // store the read byte here, then pass into the appropriate setter functions

	var_name.subBytes(2);
	// var_name.setMessage(channelMessage "Channel Pressure");
	file.read(reinterpret_cast<char*>(&helper), 1);
	var_name.setData1(helper);
	// no 2nd databyte, how to handle?
}

void eventPitchBend(std::ifstream& file, MidiChunk& var_name) {
	uint8_t helper; // store the read byte here, then pass into the appropriate setter functions

	var_name.subBytes(2);
	// var_name.setMessage(channelMessage "Pitch Bend");
	file.read(reinterpret_cast<char*>(&helper), 1);
	var_name.setData1(helper);
	file.read(reinterpret_cast<char*>(&helper), 1);
	var_name.setData2(helper);
	// NOTE: when printing this, both bytes should make up a 14 bit val that tells us abt the pitch bend. 
}