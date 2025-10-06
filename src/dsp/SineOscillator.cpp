#include "include/SineOscillator.h"
#include <cmath>

//Drawing the next piece of the waveform into the speaker buffer
void SineOscillator::Process(float* out, int numFrames)
{
    //How much of the sine wave should advance per sample
    const float phaseInc = 2.0 * M_PI * m_Frequency / m_SampleRate;

    //For each sample I will calculate the sine of the current phase
    for(int i = 0; i < numFrames; ++i)
    {
        float s = std::sin(m_Phase);

        out[i * 2 + 0 ] =  s;
        out[i * 2 + 1 ] = s;

        m_Phase += phaseInc;

        //To loop the wave perfectly when it finishes a cycle I am wrapping it back to 0 to create a cycle
        if(m_Phase > 2.0f * M_PI)
        {
            m_Phase -= 2.0f * M_PI;
        }
    }

}