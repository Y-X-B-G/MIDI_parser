#pragma once
#include <fstream>
#include <iostream>
#include "event.hpp"

class MidiChunk {
public:
	//MidiChunk() = delete;
	/*
	MidiChunk() {
		this->message = channelMessage::metaEvent;
	}
	*/
	int getTicks();
	
	int getBytes();

	channelMessage getChannelMessage();

	uint8_t getdata1();

	uint8_t getdata2();

	void setTicks(int numtick);

	void addTicks(int numtick);

	void shiftTicks();

	void setBytes(int numBytes);

	void addBytes(int numBytes);

	void setMessage(channelMessage mess);

	void setData1(uint8_t data);

	void setData2(uint8_t data);


private:
	int ticks{ 0 };
	int bytes{ 0 };
	channelMessage message{ channelMessage::metaEvent };
	uint8_t data1{ 0 };
	[[maybe_unused]] uint8_t data2{ 0 };
};


void tickHandler(std::ifstream &file, MidiChunk& chunk);

[[nodiscard]] bool tickTranslate(const int rawData, int &tick);