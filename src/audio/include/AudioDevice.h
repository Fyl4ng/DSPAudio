#pragma once
#include <RtAudio.h>
#include <functional>
#include <vector>


class AudioDevice
{
public:

    //Doing this callback so I can store and call any function or lambda that will match this shape
    //so instead of hard-coding the dsp work we can just call the lambda on device start
    using Callback = std::function<void(float*, int)>;

    AudioDevice(unsigned int sampleRate = 48000, unsigned int bufferSize = 512);
    ~AudioDevice();

    void Start(Callback callback);
    void Stop();

private:

    static int AudioCallback(void* outBuffer , void*, unsigned int bufferFrames,
                                double, RtAudioStreamStatus, void* userData);

    RtAudio m_Audio;
    Callback m_UserCallback;

    unsigned int m_SampleRate;
    unsigned int m_BufferSize;
};