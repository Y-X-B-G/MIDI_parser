#pragma once
#include <fstream>
#include <string>
#include <assert.h>
#include <map>
#include <iostream>

/*
// may need to fix this file later. this is for channel messages 8n-En NOT meta events.
struct eventReturn {
    std::string type;
    std::string dataname1;
    std::string dataname2;
    int databyte1;
    int databyte2; // set to -1 if only 1 data byte possibly?
};
*/

enum class channelMessage : uint8_t {
    // meta events
    seqNum = 0x00,
    text = 0x01,
    copyright = 0x02,
    trackName = 0x03,
    instName = 0x04,
    lyrics = 0x05,
    marker = 0x06,
    cuePoint = 0x07,
    channelPrefix = 0x20,
    endOfTrack = 0x2F, //important and MUST end every track
    tempo = 0x51, //important
    smpteOffset = 0x54,
    timeSign = 0x58,
    seqSpecific = 0x7F,
    // channel messages
    noteOff = 0x80,
    noteOn = 0x90,
    polyKeyPressure = 0xA0,
    controlChange = 0xB0,
    programChange = 0xC0,
    channelPressure = 0xD0,
    pitchBend = 0xE0,
    metaEvent = 0xFF,
};

class MidiChunk {
public:
    //MidiChunk() = delete;
    /*
    MidiChunk() {
        this->message = channelMessage::metaEvent;
    }
    */
    const int& getTicks() const;

    const int& getBytes() const;

    bool zeroBytes() const;

    const channelMessage& getChannelMessage() const;

    const int& getTracks() const;

    bool zeroTracks() const;

    const uint8_t& getdata1() const;

    const uint8_t& getdata2() const;

    void setTicks(int numtick);

    void addTicks(int numtick);

    void shiftTicks();

    void setBytes(int numBytes);

    void addBytes(int numBytes);

    void subBytes(int numBytes);

    void setMessage(channelMessage mess);

    void setTracks(int numTracks);

    void subTracks(int numTracks);

    void setData1(uint8_t data);

    void setData2(uint8_t data);

    void setData3(uint8_t data);

    void setChannel(int channel);

    void resetChunk();

    void printChunkInfo();

       
private:
    int ticks{ 0 };
    int bytes{ 0 }; //Set to the number of bytes in the current header and subtract as we read to keep track of which track we are in
    int tracks{ 0 }; //Set when reading the header 
    channelMessage message{ channelMessage::metaEvent };
    int channel{ 0 };
    uint8_t data1{ 0 };
    [[maybe_unused]] uint8_t data2{ 0 };
    [[maybe_unused]] uint8_t data3{ 0 };
    std::map<channelMessage, std::string> statusMap{ {channelMessage::noteOff, "note Off"}, {channelMessage::noteOn, "note On"},
    {channelMessage::polyKeyPressure, "Polyphonic key pressure"}, {channelMessage::controlChange, "Control Change"},
    {channelMessage::programChange, "Program Change"}, {channelMessage::channelPressure, "Channel Pressure"},
    {channelMessage::pitchBend, "Pitch Bend"}, {channelMessage::metaEvent, "Meta Event"} };
};

typedef void (MidiChunk::*subBytes)(int);

enum class programChangeTable {
    acousticGrandPiano = 1,
    brightAcousticPiano = 2,
    electricGrandPiano = 3,
    honkyTonkPiano = 4,
    electricPiano1 = 5,
    electricPiano2 = 6,
    harpsichord = 7,
    clavinet = 8,
    celesta = 9,
    glockenspiel = 10,
    musicBox = 11,
    vibraphone = 12,
    marimba = 13,
    xylophone = 14,
    tubularBells = 15,
    dulcimer = 16,
    drawbarOrgan = 17,
    percussiveOrgan = 18,
    rockOrgan = 19,
    churchOrgan = 20,
    reedOrgan = 21,
    accordion = 22,
    harmonica = 23,
    tangoAccordion = 24,
    guitarNylon = 25,
    acousticGuitarSteel = 26,
    electricGuitarJazz = 27,
    electricGuitarClean = 28,
    electricGuitarMuted = 29,
    overdrivenGuitar = 30,
    distortionGuitar = 31,
    guitarHarmonics = 32,
    acousticBass = 33,
    electricBassFinger = 34,
    electricBassPick = 35,
    fretlessBass = 36,
    slapBass1 = 37,
    slapBass2 = 38,
    synthBass1 = 39,
    synthBass2 = 40,
    violin = 41,
    viola = 42,
    cello = 43,
    contrabass = 44,
    tremoloStrings = 45,
    pizzicatoStrings = 46,
    orchestralHarp = 47,
    timpani = 48,
    stringEnsemble1 = 49,
    stringEnsemble2 = 50,
    synthStrings1 = 51,
    synthStrings2 = 52,
    choirAahs = 53,
    voiceOohs = 54,
    synthVoice = 55,
    orchestraHit = 56,
    trumpet = 57,
    trombone = 58,
    tuba = 59,
    mutedTrumpet = 60,
    frenchHorn = 61,
    brassSection = 62,
    synthBrass1 = 63,
    synthBrass2 = 64,
    sopranoSax = 65,
    altoSax = 66,
    tenorSax = 67,
    baritoneSax = 68,
    oboe = 69,
    englishHorn = 70,
    bassoon = 71,
    clarinet = 72,
    piccolo = 73,
    flute = 74,
    recorder = 75,
    panFlute = 76,
    blownBottle = 77,
    shakuhachi = 78,
    whistle = 79,
    ocarina = 80,
    lead1Square = 81,
    lead2Sawtooth = 82,
    lead3Calliope = 83,
    lead4Chiff = 84,
    lead5Charang = 85,
    lead6Voice = 86,
    lead7Fifths = 87,
    lead8BassLead = 88,
    pad1NewAge = 89,
    pad2Warm = 90,
    pad3Polysynth = 91,
    pad4Choir = 92,
    pad5Bowed = 93,
    pad6Metallic = 94,
    pad7Halo = 95,
    pad8Sweep = 96,
    fx1Rain = 97,
    fx2Soundtrack = 98,
    fx3Crystal = 99,
    fx4Atmosphere = 100,
    fx5Brightness = 101,
    fx6Goblins = 102,
    fx7Echoes = 103,
    fx8SciFi = 104,
    sitar = 105,
    banjo = 106,
    shamisen = 107,
    koto = 108,
    kalimba = 109,
    bagPipe = 110,
    fiddle = 111,
    shanai = 112,
    tinkleBell = 113,
    agogo = 114,
    steelDrums = 115,
    woodblock = 116,
    taikoDrum = 117,
    melodicTom = 118,
    synthDrum = 119,
    reverseCymbal = 120,
    guitarFretNoise = 121,
    breathNoise = 122,
    seashore = 123,
    birdTweet = 124,
    telephoneRing = 125,
    helicopter = 126,
    applause = 127,
    gunshot = 128,
};

static const std::string instrument[] = {
    "INVALID",
    "Acoustic Grand Piano",
    "Bright Acoustic Piano",
    "Electric Grand Piano",
    "Honky-tonk Piano",
    "Electric Piano 1",
    "Electric Piano 2",
    "Harpsichord",
    "Clavi",
    "Celesta",
    "Glockenspiel",
    "Music Box",
    "Vibraphone",
    "Marimba",
    "Xylophone",
    "Tubular Bells",
    "Dulcimer",
    "Drawbar Organ",
    "Percussive Organ",
    "Rock Organ",
    "Church Organ",
    "Reed Organ",
    "Accordion",
    "Harmonica",
    "Tango Accordion",
    "Guitar (nylon)",
    "Acoustic Guitar (steel)",
    "Electric Guitar (jazz)",
    "Electric Guitar (clean)",
    "Electric Guitar (muted)",
    "Overdriven Guitar",
    "Distortion Guitar",
    "Guitar Harmonics",
    "Acoustic Bass",
    "Electric Bass (finger)",
    "Electric Bass (pick)",
    "Fretless Bass",
    "Slap Bass 1",
    "Slap Bass 2",
    "Synth Bass 1",
    "Synth Bass 2",
    "Violin",
    "Viola",
    "Cello",
    "Contrabass",
    "Tremolo Strings",
    "Pizzicato Strings",
    "Orchestral Harp",
    "Timpani",
    "String Ensemble 1",
    "String Ensemble 2",
    "SynthStrings 1",
    "SynthStrings 2",
    "Choir Aahs",
    "Voice Oohs",
    "Synth Voice",
    "Orchestra Hit",
    "Trumpet",
    "Trombone",
    "Tuba",
    "Muted Trumpet",
    "French Horn",
    "Brass Section",
    "SynthBrass 1",
    "SynthBrass 2",
    "Soprano Sax",
    "Alto Sax",
    "Tenor Sax",
    "Baritone Sax",
    "Oboe",
    "English Horn",
    "Bassoon",
    "Clarinet",
    "Piccolo",
    "Flute",
    "Recorder",
    "Pan Flute",
    "Blown Bottle",
    "Shakuhachi",
    "Whistle",
    "Ocarina",
    "Lead 1(square)",
    "Lead 2 (sawtooth)",
    "Lead 3 (calliope)",
    "Lead 4 (chiff)",
    "Lead 5 (charang)",
    "Lead 6 (voice)",
    "Lead 7 (fifths)",
    "Lead 8 (bass+lead)",
    "Pad 1 (new age)",
    "Pad 2 (warm)",
    "Pad 3 (polysynth)",
    "Pad 4 (choir)",
    "Pad 5 (bowed)",
    "Pad 6 (metallic)",
    "Pad 7 (halo)",
    "Pad 8 (sweep)",
    "FX 1 (rain)",
    "FX 2 (soundtrack)",
    "FX 3 (crystal)",
    "FX 4 (atmosphere)",
    "FX 5 (brightness)",
    "FX 6 (goblins)",
    "FX 7 (echoes)",
    "FX 8 (sci-fi)",
    "Sitar",
    "Banjo",
    "Shamisen",
    "Koto",
    "Kalimba",
    "Bag Pipe",
    "Fiddle",
    "Shanai",
    "Tinkle Bell",
    "Agogo",
    "Steel Drums",
    "Woodblock",
    "Taiko Drum",
    "Melodic Tom",
    "Synth Drum",
    "Reverse Cymbal",
    "Guitar Fret Noise",
    "Breath Noise",
    "Seashore",
    "Bird Tweet",
    "Telephone Ring",
    "Helicopter",
    "Applause",
    "Gunshot"
};


void tickHandler(std::ifstream& file, MidiChunk& chunk);

[[nodiscard]] bool tickTranslate(const int rawData, int& tick);

void channelMsgHandler(std::ifstream& file, MidiChunk& chunk);

void midiHeaderHandler(std::ifstream& file, MidiChunk& var_name);

void trackHeaderHandler(std::ifstream& file, MidiChunk& var_name);

void eventOneByte(std::ifstream& file, MidiChunk& var_name);

void eventTwoByte(std::ifstream& file, MidiChunk& var_name);

void eventThreeByte(std::ifstream& file, MidiChunk& var_name);

void metaEventHandler(std::ifstream& file, MidiChunk& var_name);