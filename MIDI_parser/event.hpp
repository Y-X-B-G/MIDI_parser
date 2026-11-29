#pragma once
#include <fstream>
#include <string>

// may need to fix this file later. this is for channel messages 8n-En NOT meta events.
struct eventReturn {
    std::string type;
    std::string dataname1;
    std::string dataname2;
    int databyte1;
    int databyte2; // set to -1 if only 1 data byte possibly?
};

enum channelMessages {
    noteOff = 0x80,
    noteOn = 0x90,
    polyKeyPressure = 0xA0,
    controlChange = 0xB0,
    programChange = 0xC0,
    channelPressure = 0xD0,
    pitchBend = 0xE0,
    metaEvent = 0xFF, 
};

enum programChangeTable {
    acousticGrandPiano = 1,


};