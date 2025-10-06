#pragma once
#include <cmath>

class SineOscillator
{
public:

    explicit SineOscillator(float sampleRate) : m_SampleRate(sampleRate) {}

    inline void SetFrequency(float f) { m_Frequency = f; }

    void Process(float* out, int numFrames);

private:

    float m_SampleRate;
    float m_Frequency { 440.0};
    float m_Phase { 0.0 };
};