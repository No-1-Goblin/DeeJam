#include "AudioHandler.h"

// Initialise the music stream
void AudioHandler::init()
{
    Instance = this;
    memset(&stream, 0, sizeof(stream));

    stream.sampling_rate = 22050;
    stream.buffer_length = 2 * DEFAULT_MUSIC_BUFFER_LEN;
    stream.format = MM_STREAM_16BIT_MONO;
    stream.timer = MM_TIMER0;
    // We call manually as these calls are quite expensive if they aren't done every frame, and can interrupt rendering
    stream.manual = true;
    stream.callback = callback;
    mmStreamOpen(&stream);
}

// Set the currently playing music track, we also close the already open music file
void AudioHandler::setTrack(std::string filePath) {
    trackFilePath = filePath;
    if (file)
    {
        fclose(file);
        file = nullptr;
    }

    file = fopen(("nitro:/" + trackFilePath + ".raw").c_str(), "rb");
}

// Callback function called by maxmod, streams data from the music file on "disk"
// Originally tried a buffer approach, where larger sections of music are loaded every few frames to minimise filesystem calls, but big fread calls are too expensive compared to lots of little ones each frame
// Called manually at the end of each frame
mm_word AudioHandler::callbackFunction(mm_word length, mm_addr dest, mm_stream_formats format) {
    s16* output = (s16*)dest;
    if (playing) {
        if (file) {
            size_t readTotal = 0;
            readTotal = fread(output + readTotal, sizeof(s16), length, file);
            // This means we hit the end of the file, so loop back to the beginning
            // Structured in this weird way to minimise fread and fseek calls since they are giga expensive
            while (readTotal != length)
            {
                clearerr(file);
                fseek(file, 0, SEEK_SET);
                readTotal += fread(output + readTotal, sizeof(s16), length - readTotal, file);
            }
        }
    } else {
        // No music playing so we play silence
        memset(output, 0, length * sizeof(s16));
    }
    return length;
}