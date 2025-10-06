#include "audio/include/AudioDevice.h"
#include "dsp/include/SineOscillator.h"
#include  <iostream>

int main()
{
   try 
   {
     AudioDevice device(48000, 512);
     SineOscillator oscillator(48000.0f);
     oscillator.SetFrequency(440.f);

     device.Start([&](float * out, int frames)
    {
        oscillator.Process(out, frames);
    });

    std::cout << "Playing a 440hz sine... Press enter to leave\n";
    std::cin.get();
    device.Stop();


   } 
   catch (std::exception& e) 
   {
     std::cerr << "Error" << e.what() << "\n";
     return 1;
   }

   return 0;
}
