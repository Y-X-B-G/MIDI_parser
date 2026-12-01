#include "event.hpp"

class MidiChunk {
public:

private:
	int ticks{0};
	int bytes{0};
	channelMessages message; //THERE IS A BUG IF THIS EVER GETS DEFAULT INITALIZED UNTIL I CAN FIX THIS DO NOT USE
};