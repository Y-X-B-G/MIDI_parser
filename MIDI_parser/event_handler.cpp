
#include "event.hpp"
#include "bitmanip.hpp"

void channelMsgHandler(std::ifstream &file, MidiChunk &chunk) {
	/*
	@params
		std::ifstream file - A MIDI filesteam with a tick byte ready to read
	*/
	uint8_t currentByte{0};
	readBytesIntoType(file, currentByte);
	//file.read(reinterpret_cast<char*>(&currentByte), 1);

	if (currentByte < 0x80) {
		std::cout << "Running Status Detected." << std::endl;
		// handler called will need to be passed statusByte NOT currentByte
		return;
	}
	else if (currentByte >= 0xF0) {
		//Handles meta events
		chunk.setMessage(channelMessage::metaEvent);
		chunk.setChannel(-1);

		
	} else {
		chunk.setMessage(static_cast<channelMessage>(currentByte & 0xF0));
		chunk.setChannel(static_cast<int>(currentByte & 0x0F));
		//need to set the channel number as well don't forget to change resetfunction
	}

	//Metaevent calls
	/*
	if (currentByte >= 0xF0) {
		std::cout << "Meta event or SysEx." << std::endl;
		// FF -> meta, F0 or F7 -> SysEx, ignore message?
		

		return;
	}
	*/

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
		case (static_cast<int>(channelMessage::metaEvent)):
			metaEventHandler(file, chunk);
			break;
	}
}

void metaEventHandler(std::ifstream& file, MidiChunk& var_name) {
	uint8_t eventType{ 0 };
	readBytesIntoType(file, eventType);
	switch (static_cast<int>(eventType)) {
		case (static_cast<int>(metaEventTable::seqNum)):

			break;
		case (static_cast<int>(metaEventTable::text)):

			break;
		case (static_cast<int>(metaEventTable::copyright)):

			break;
		case (static_cast<int>(metaEventTable::trackName)):

			break;
		case (static_cast<int>(metaEventTable::instName)):

			break;
		case (static_cast<int>(metaEventTable::lyrics)):

			break;
		case (static_cast<int>(metaEventTable::marker)):

			break;
		case (static_cast<int>(metaEventTable::cuePoint)):

			break;
		case (static_cast<int>(metaEventTable::channelPrefix)):

			break;
		case (static_cast<int>(metaEventTable::endOfTrack)):
			var_name.subTracks(1);
			break;
		case (static_cast<int>(metaEventTable::tempo)):

			break;
		case (static_cast<int>(metaEventTable::smpteOffset)):

			break;
		case (static_cast<int>(metaEventTable::timeSign)):

			break;
		case (static_cast<int>(metaEventTable::seqSpecific)):

			break;
	}
	// a switch statement will likely be needed here too so we can tell it which byte reader to call
}


void midiHeaderHandler(std::ifstream& file, MidiChunk& var_name) {
	/*
	@params
		std::ifstream file - A MIDI filesteam with a tick byte ready to read
		MidiChunk var_name -
	*/
	uint64_t firstBytes{0};
	uint16_t currentBytes{0};
	
	readBytesIntoType(file, firstBytes);

	// First 8 bytes of valid MIDI are ALWAYS: 4D 54 68 64 00 00 00 06, ignore file if not the case here
	if (firstBytes != 0x4D54686400000006) {
		std::cout << "MIDI Header BAD." << std::endl;
		std::abort();
	}

	currentBytes = 0;
	readBytesIntoType(file, currentBytes);
	//file.read(reinterpret_cast<char*>(&currentBytes), 2);
	std::cout << "Type " << currentBytes << " MIDI, "; // prints MIDI type as integer (0-2)

	currentBytes = 0;
	readBytesIntoType(file, currentBytes);
	//file.read(reinterpret_cast<char*>(&currentBytes), 2);

	var_name.setTracks(currentBytes); // set midiChunk tracks num
	std::cout << "Num of tracks: " << currentBytes << ", "; // prints num of tracks as integer (0-16)

	currentBytes = 0;
	readBytesIntoType(file, currentBytes);
	//file.read(reinterpret_cast<char*>(&currentBytes), 2);
	std::cout << "Division: " << currentBytes << std::endl; // prints ticks per quarter note as integer (0-16)
}

void trackHeaderHandler(std::ifstream& file, MidiChunk& var_name) {
	/*
	@params
		std::ifstream file - A MIDI filesteam with a tick byte ready to read
		MidiChunk var_name -
	*/
	uint32_t currentBytes{0};
	readBytesIntoType(file, currentBytes);
	if (currentBytes != 0x4D54726B) {
		std::cout << "Track Header BAD." << std::endl;
		// need to figure out what to do with track header + data in this case
	}
	//file.read(reinterpret_cast<char*>(&currentBytes), 4);
	currentBytes = 0;
	readBytesIntoType(file, currentBytes);
	var_name.setBytes(currentBytes);
}


void eventOneByte(std::ifstream& file, MidiChunk& var_name) {
	/*
	@params
		std::ifstream file - A MIDI filesteam with a tick byte ready to read
		MidiChunk var_name - 
	*/
	uint8_t helper; // store the read byte here, then pass into the appropriate setter functions

	var_name.subBytes(1);
	readBytesIntoType(file, helper);
	//file.read(reinterpret_cast<char*>(&helper), 1);
	var_name.setData1(helper);
}

void eventTwoByte(std::ifstream& file, MidiChunk &var_name) {
	/*
	@params
		std::ifstream file - A MIDI filesteam with a tick byte ready to read
		MidiChunk var_name -
	*/
	uint16_t helper{0}; // store the read byte here, then pass into the appropriate setter functions

	var_name.subBytes(2);
	//file.read(reinterpret_cast<char*>(&helper), 2);
	readBytesIntoType(file, helper);

	uint8_t byteOne = static_cast<uint8_t>((helper & 0xFF00) >> 8);
	uint8_t byteTwo = static_cast<uint8_t>(helper & 0x00FF);

	var_name.setData1(byteOne);
	var_name.setData2(byteTwo);
}