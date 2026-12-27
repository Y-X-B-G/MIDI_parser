#include <iostream>
#include <string_view>
#include "event.hpp"
#include "bitmanip.hpp"

int main()
{
	std::cout << "Select Mode" << std::endl;
	std::cout << "Input 0 for file reading" << std::endl;
	std::cout << "Input 1 for tick reading" << std::endl;
	std::cout << "Input 2 for file reading byte by byte" << std::endl;

	static int mode{0};
	std::cin >> mode;

	switch (mode) {
	case 0:
	{
		//opens file
		[[maybe_unused]] std::string filename;
		std::cout << "Enter file name: ";
		std::cin >> filename;
		std::ifstream midiFile(filename, std::ifstream::binary);
		//Just use one instance of the chunk class and reset values as needed?
		MidiChunk currentChunk;
		midiHeaderHandler(midiFile, currentChunk);
		while (!currentChunk.zeroTracks()) {
			trackHeaderHandler(midiFile, currentChunk);
			while (!currentChunk.zeroBytes()) {
				tickHandler(midiFile, currentChunk);
				channelMsgHandler(midiFile, currentChunk);
				currentChunk.printChunkInfo();
				currentChunk.resetChunk();
			}
			//At the end of the current track decrease the number of tracks
			currentChunk.subTracks(1);
		}
		break;
	}

	case 2:
	{
		//opens file
		[[maybe_unused]] std::string filename;
		std::cout << "Enter file name: " << std::endl;
		std::cin >> filename;
		std::ifstream midiFile(filename, std::ifstream::binary);
		while (mode == 2) {
			uint16_t firstBytes{0};
			readBytesIntoType(midiFile, firstBytes);
			//midiFile.read(reinterpret_cast<char*>(&firstBytes), 2);
			if (firstBytes == 0x4D54) {
				std::cout << "The byte is 0x4d" << std::endl;
			}
			std::cout << firstBytes << std::endl;
			std::cout << "Type 2 to continue reading" << std::endl;
			std::cin >> mode;
		}
		break;
	}
	default:
	{
		//Loop for each chunk
		while (true) {
			int totalTick{ 0 };
			bool diffChunk{ false };
			//Loop for each tick
			do {
				int currentHex{ 0 };
				std::cout << "Please input hex value: ";
				std::cin >> std::hex >> currentHex;
				diffChunk = tickTranslate(currentHex, totalTick);
			} while (!diffChunk);
			std::cout << "Ticks: " << totalTick << std::endl;
		}
		break;
	}
	}
	return 0;
}