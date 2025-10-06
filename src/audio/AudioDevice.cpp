#include "include/AudioDevice.h"
#include "RtAudio.h"
#include <iostream>
#include <stdexcept>
#include <utility>

AudioDevice::AudioDevice(unsigned int sampleRate, unsigned int bufferSize)
    : m_SampleRate(sampleRate), m_BufferSize(bufferSize) {}

AudioDevice::~AudioDevice()
{
    Stop();
}

 int AudioDevice::AudioCallback(void* outBuffer , void*, unsigned int bufferFrames, double, RtAudioStreamStatus, void* userData)
 {
    auto* self = static_cast<AudioDevice*>(userData);
    float* out = static_cast<float*>(outBuffer);
    self->m_UserCallback(out, static_cast<int>(bufferFrames));

    return 0;

 }

 void AudioDevice::Start(Callback callback)
 {
    if(m_Audio.getDeviceCount() < 1)
    {
        throw std::runtime_error("Program couldn't find any audio device");
    }

    m_UserCallback = std::move(callback);
    //Using Move here to convert or callback into a rvalue, allowing the function to move assignment 
    //to transfer ownership of any heap storage without copying, it is faster and guarantees we not keeping 2 copies

    RtAudio::StreamParameters outParams;
    outParams.deviceId = m_Audio.getDefaultOutputDevice();
    outParams.nChannels = 2;

    RtAudio::StreamOptions options;
    options.flags = RTAUDIO_HOG_DEVICE | RTAUDIO_SCHEDULE_REALTIME;
    //Hog -> Ask to reserve the device exclusively 
    //Schedule Realtime -> Request real time scheduling for the audio thread
    
    m_Audio.openStream(
        &outParams, 
        nullptr, 
        RTAUDIO_FLOAT32, 
        m_SampleRate, 
        &m_BufferSize,
        &AudioDevice::AudioCallback,
        this, 
        &options
    );

    m_Audio.startStream();
    
 }

 void AudioDevice::Stop()
 {
    if(m_Audio.isStreamOpen())
    {
        m_Audio.stopStream();
        m_Audio.closeStream();
    }
 }
                               
