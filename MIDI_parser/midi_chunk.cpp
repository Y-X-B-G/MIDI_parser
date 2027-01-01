#include "event.hpp"

const int& MidiChunk::getTicks()  const {
	return this->ticks;
};

const int& MidiChunk::getBytes()  const {
	return this->bytes;
};

bool MidiChunk::zeroBytes()  const {
	return this->bytes <= 0;
};

const channelMessage& MidiChunk::getChannelMessage()  const {
	return this->message;
};

const int& MidiChunk::getTracks()  const {
	return this->tracks;
};

bool MidiChunk::zeroTracks()  const {
	return this->tracks <= 0;
};

const uint8_t& MidiChunk::getdata1()  const {
	return this->data1;
};

const uint8_t& MidiChunk::getdata2()  const {
	return this->data2;
};

void MidiChunk::setTicks(int numtick) {
	this->ticks = numtick;
};

void MidiChunk::addTicks(int numtick) {
	this->ticks += numtick;
};

void MidiChunk::shiftTicks() {
	this->ticks <<= 7;
};

void MidiChunk::setBytes(int numBytes) {
	this->bytes = numBytes;
};

void MidiChunk::addBytes(int numBytes) {
	this->bytes += numBytes;
};

void MidiChunk::subBytes(int numBytes) {
	assert(this->getBytes() >= numBytes);
	this->bytes -= numBytes;
};

void MidiChunk::setMessage(channelMessage mess) {
	this->message = mess;
};

void MidiChunk::setTracks(int numTracks) {
	this->tracks = numTracks;
};

void MidiChunk::subTracks(int numTracks) {
	assert(this->getTracks() >= numTracks);
	this->tracks -= numTracks;
};

void MidiChunk::setData1(uint8_t data) {
	this->data1 = data;
};

void MidiChunk::setData2(uint8_t data) {
	this->data2 = data;
};

void MidiChunk::setData3(uint8_t data) {
	this->data3 = data;
};

void MidiChunk::resetChunk() {
	this->setTicks(0);
	this->setData1(0);
	this->setData2(0);
	this->setData3(0);
	this->setChannel(0);

};

void MidiChunk::setChannel(int channel) {
	this->channel = channel;
}

void MidiChunk::printChunkInfo() {
	std::cout << "Delay: " << ticks << ", ";
	std::cout << "Status Byte: " << this->statusMap[this->message] << ", ";

	switch (static_cast<int>(this->message)) {
	case (static_cast<int>(channelMessage::noteOff)):
		std::cout << "Note Off: " << static_cast<int>(this->data1) << ", ";
		std::cout << "Release Velocity: " << static_cast<int>(this->data2);
		break;
	case (static_cast<int>(channelMessage::noteOn)):
		std::cout << "Note On: " << static_cast<int>(this->data1) << ", ";
		std::cout << "Release Velocity: " << static_cast<int>(this->data2);
		break;
	case (static_cast<int>(channelMessage::polyKeyPressure)):
		//two data bytes
		std::cout << "Note: " << static_cast<int>(this->data1) << ", ";
		std::cout << "Pressure: " << static_cast<int>(this->data2);
		break;
	case (static_cast<int>(channelMessage::controlChange)):
		//See chat
		std::cout << "control change"; //This probably needs to change but im lazy
		break;
	case (static_cast<int>(channelMessage::programChange)):
		//instrument change
		std::cout << "Instrument change to " << instrument[static_cast<int>(this->data1)];
		break;
	case (static_cast<int>(channelMessage::channelPressure)):
		std::cout << "Channel Pressure: " << static_cast<int>(this->data1);
		break;
	case (static_cast<int>(channelMessage::pitchBend)):
		std::cout << ((static_cast<uint16_t>(this->data2 & 0x7F) << 7) | (static_cast<uint16_t>(this->data1 & 0x7F)));
		break;
	case (static_cast<int>(channelMessage::tempo)):
		int temp {0};
		temp |= this->data1;
		temp <<= 8;
		temp |= this->data2;
		temp <<= 8;
		temp |= this->data3;
		std::cout << "META EVENT Tempo: " << (60000000 / temp) << " BPM";
		// bpm = 60,000,000 / tempo
		break;
	case (static_cast<int>(channelMessage::endOfTrack)):
		std::cout << "META EVENT End of Track " << "[track num]"; // TODO: track number goes here.
		break;
	}
	std::cout << std::endl;
}