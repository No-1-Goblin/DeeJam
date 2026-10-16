#pragma once
#include <string>
#include <nds.h>
#include <maxmod9.h>

#define DEFAULT_MUSIC_BUFFER_LEN 4000

class AudioHandler {
    public:
        inline static AudioHandler* Instance = nullptr;

        static mm_word callback(mm_word length, mm_addr dest,  mm_stream_formats format) {return Instance->callbackFunction(length, dest, format);}
        void setTrack(std::string filePath);
        void setPlaying(bool play) {playing = play;};
        void init();
        mm_word callbackFunction(mm_word length, mm_addr dest, mm_stream_formats format);
    protected:
        std::string trackFilePath = "";             // File path to the music file to stream from
        bool playing = false;                       // Whether music is currently playing, will stream silence if not
        mm_stream stream;                           // Our audio stream, used by maxmod
        FILE* file = nullptr;                       // Our open music file, we keep this open to minimise filesystem calls
};