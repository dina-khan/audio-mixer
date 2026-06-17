#pragma once

#include <JuceHeader.h>
using namespace juce;

//==============================================================================
/** The DJAudioPlayer class inherits from AudioSource 
* to produce and manage audio streams. 
* It controls the source of the audio, 
* play, pause, volume, speed, position etc */
class DJAudioPlayer : public juce::AudioSource
{

public:
    /** Constructor
    * takes input reference to instance of AudioFormatManager */
    DJAudioPlayer(AudioFormatManager& _formatManager);

    /** Destructor */
    ~DJAudioPlayer();

    /** Prepares to play the audio,
    * takes input of the number of samples expected per block, and sample rate of the output */
    void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;

    /** This function is called to get the next block of audio,
    * takes input reference to buffer which will be filled */
    void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill) override;

    /** Frees unrequired resources */
    void releaseResources() override;

    /** Takes input URL of a file and loads the file into the player*/
    void loadURL(URL audioURL);

    /** Takes input gain and sets gain of audio player to the input */
    void setGain(double gain);

    /** Takes a double input and sets the speed of the audio player to the input */
    void setSpeed(double ratio);

    /** Sets position of the audio player to input position*/
    void setPosition(double posInSecs);

    /** Takes an input relative position
    * Converts it to the corresponding position in seconds
    * Sets the position of the audio player to the position in seconds */
    void setPositionRelative(double pos);

    /** Starts the audio player */
    void start();

    /** Stops the audio player */
    void stop();

    /** Returns relative position of audio player */
    double getPositionRelative();

    //// START OF CODE I WROTE MYSELF ////
    //// ADAPTED FROM DJAudioPlayer::getPositionRelative() ////

    ////I wrote the following two functions for use in DeckGUI////

    /** Returns current position of audio player in seconds */
    double getPosition();

    /** Returns length of audio player in seconds */
    double getLengthInSeconds();

    //// END OF CODE I WROTE MYSELF ////

private:
    /** Audio format manager reference */
    AudioFormatManager& formatManager;
    /** Audio format reader source pointer */
    std::unique_ptr<AudioFormatReaderSource> readerSource;
    /** Creating an audio transport source */ 
    AudioTransportSource transportSource;
    /** Creating a resampling source */
    ResamplingAudioSource resampleSource{&transportSource, false, 2};
};
