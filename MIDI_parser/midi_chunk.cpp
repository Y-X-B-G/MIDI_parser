#include "event.hpp"

int MidiChunk::getTicks() {
	return this->ticks;
};

int MidiChunk::getBytes() {
	return this->bytes;
};

bool MidiChunk::zeroBytes() {
	return this->bytes <= 0;
};

channelMessage MidiChunk::getChannelMessage() {
	return this->message;
};

int MidiChunk::getTracks() {
	return this->tracks;
};

bool MidiChunk::zeroTracks() {
	return this->tracks <= 0;
};

uint8_t MidiChunk::getdata1() {
	return this->data1;
};

uint8_t MidiChunk::getdata2() {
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

void MidiChunk::resetChunk() {
	this->setTicks(0);
	this->setData1(0);
	this->setData2(0);

};

void MidiChunk::printChunkInfo() {
	std::cout << "Delay: " << ticks << ", ";
	std::cout << "Status Byte: " << this->statusMap[this->getChannelMessage()] << ", ";

}