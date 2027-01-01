
#include "event.hpp"
#include "bitmanip.hpp"

void channelMsgHandler(std::ifstream &file, MidiChunk &chunk) {
	/*
	@params
		std::ifstream file - A MIDI filesteam with a tick byte ready to read
	*/
	uint8_t currentByte{0};
	readBytesIntoTypeSubBytesInChunk(file, currentByte, [&chunk](int x) {chunk.subBytes(x); });
	//readBytesIntoType(file, currentByte);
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
	readBytesIntoTypeSubBytesInChunk(file, eventType, [&var_name](int x) {var_name.subBytes(x); });
	switch (static_cast<int>(eventType)) {
		case (static_cast<int>(channelMessage::seqNum)):
			var_name.setMessage(channelMessage::seqNum);
			break;
		case (static_cast<int>(channelMessage::text)):
			var_name.setMessage(channelMessage::text);
			break;
		case (static_cast<int>(channelMessage::copyright)):
			var_name.setMessage(channelMessage::copyright);
			break;
		case (static_cast<int>(channelMessage::trackName)):
			var_name.setMessage(channelMessage::trackName);
			break;
		case (static_cast<int>(channelMessage::instName)):
			var_name.setMessage(channelMessage::instName);
			break;
		case (static_cast<int>(channelMessage::lyrics)):
			var_name.setMessage(channelMessage::lyrics);
			break;
		case (static_cast<int>(channelMessage::marker)):
			var_name.setMessage(channelMessage::marker);
			break;
		case (static_cast<int>(channelMessage::cuePoint)):
			var_name.setMessage(channelMessage::cuePoint);
			break;
		case (static_cast<int>(channelMessage::channelPrefix)):
			var_name.setMessage(channelMessage::channelPrefix);
			break;
		case (static_cast<int>(channelMessage::endOfTrack)):
			var_name.setMessage(channelMessage::endOfTrack);
			eventOneByte(file, var_name); // this will have to change but works as placeholder for now
			var_name.subTracks(1);
			// remember to check that a track does indeed end with this, otherwise BAD!
			break;
		case (static_cast<int>(channelMessage::tempo)):
			var_name.setMessage(channelMessage::tempo);
			eventThreeByte(file, var_name);
			break;
		case (static_cast<int>(channelMessage::smpteOffset)):
			var_name.setMessage(channelMessage::smpteOffset);
			break;
		case (static_cast<int>(channelMessage::timeSign)):
			var_name.setMessage(channelMessage::timeSign);
			break;
		case (static_cast<int>(channelMessage::seqSpecific)):
			var_name.setMessage(channelMessage::seqSpecific);
			break;
	}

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
	var_name.setTracks(currentBytes);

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

	readBytesIntoTypeSubBytesInChunk(file, helper, [&var_name](int x) {var_name.subBytes(x); });
	//readBytesIntoType(file, helper);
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
	//readBytesIntoType(file, helper);
	readBytesIntoTypeSubBytesInChunk(file, helper, [&var_name](int x) {var_name.subBytes(x); });

	uint8_t byteOne = static_cast<uint8_t>((helper & 0xFF00) >> 8);
	uint8_t byteTwo = static_cast<uint8_t>(helper & 0x00FF);

	var_name.setData1(byteOne);
	var_name.setData2(byteTwo);
}

void eventThreeByte(std::ifstream& file, MidiChunk& var_name) {
	/*
	@params
		std::ifstream file - A MIDI filesteam with a tick byte ready to read
		MidiChunk var_name -
	*/

	//var_name.subBytes(3);
	//readBytesIntoType(file, helper);
	//readBytesIntoTypeSubBytesInChunk(file, helper, [&var_name](int x) {var_name.subBytes(x); });
	uint8_t byteOne{ 0 };
	uint8_t byteTwo{ 0 };
	uint8_t byteThree{ 0 };

	// WHY TF DOESN'T THIS WORK???
	std::cout << "DEBUG" << std::endl;
	readBytesIntoTypeSubBytesInChunk(file, byteOne, [&var_name](int x) {var_name.subBytes(x); });
	std::cout << byteOne << std::endl;
	readBytesIntoTypeSubBytesInChunk(file, byteTwo, [&var_name](int x) {var_name.subBytes(x); });
	std::cout << byteTwo << std::endl;
	readBytesIntoTypeSubBytesInChunk(file, byteThree, [&var_name](int x) {var_name.subBytes(x); });
	std::cout << byteThree << std::endl;

	var_name.setData1(byteOne);
	var_name.setData2(byteTwo);
	var_name.setData3(byteThree);
}