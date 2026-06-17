#include "DJAudioPlayer.h"

/** Constructor
* takes input reference to instance of AudioFormatManager */
DJAudioPlayer::DJAudioPlayer(AudioFormatManager& _formatManager)
                            /** Initializing the audio format manager*/
                            : formatManager(_formatManager)
{
}

/** Destructor */
DJAudioPlayer::~DJAudioPlayer()
{
}

/** Prepares to play the audio,
* takes input of the number of samples expected per block, and sample rate of the output */
void DJAudioPlayer::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
    transportSource.prepareToPlay(samplesPerBlockExpected, sampleRate);
    resampleSource.prepareToPlay(samplesPerBlockExpected, sampleRate);
}

/** This function is called to get the next block of audio,
* takes input reference to buffer which will be filled */
void DJAudioPlayer::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    resampleSource.getNextAudioBlock(bufferToFill);
}

/** Frees unrequired resources */
void DJAudioPlayer::releaseResources() 
{
    transportSource.releaseResources();
    resampleSource.releaseResources();
}

/** Takes input URL of a file and loads the file into the player*/
void DJAudioPlayer::loadURL(URL audioURL)
{
    auto* reader = formatManager.createReaderFor(audioURL.createInputStream(false));
    if (reader != nullptr)
    {
        std::unique_ptr<AudioFormatReaderSource> newSource(new AudioFormatReaderSource(reader, true));
        transportSource.setSource(newSource.get(), 0, nullptr, reader->sampleRate);
        readerSource.reset(newSource.release());

    }
}

/** Takes input gain and sets gain of audio player to the input */
void DJAudioPlayer::setGain(double gain)
{
    /** Printing a message if the gain is in an unacceptable range */
    if (gain < 0 || gain > 1.0)
    {
        DBG("DJAudioPlayer::setGain gain should be between 0 and 1");
    }
    /** Otherwise, the gain of the audio player is set to the input */
    else
    {
        transportSource.setGain(gain);
    }
}

/** Takes a double input and sets the speed of the audio player to the input */
void DJAudioPlayer::setSpeed(double ratio)
{
    /** Printing a message if the speed is in an unacceptable range */
    if (ratio < 0 || ratio > 5.0)
    {
        DBG("DJAudioPlayer::setSpeed ratio should be between 0 and 100");
    }
    /** Otherwise, the resampling ration of the audio player is set to the input speed */
    else
    {
        resampleSource.setResamplingRatio(ratio);
    }
}

/** Sets position of the audio player to input position*/
void DJAudioPlayer::setPosition(double posInSecs)
{
    transportSource.setPosition(posInSecs);
}

/** Takes an input relative position
* Converts it to the corresponding position in seconds
*  */
void DJAudioPlayer::setPositionRelative(double pos)
{
    /** Printing a message if the input relative 
        position is in an unacceptable range */
    if (pos < 0 || pos > 1.0)
    {
        DBG(" DJAudioPlayer::setPositionRelative pos should be between 0 and 1");
    }
    /** If the input relative position is in the acceptable range */
    else
    {
        /** Computing the corresponding position in seconds */
        double posInSecs = pos * transportSource.getLengthInSeconds();
        /** Setting the position of the audio player to the position in seconds */
        setPosition(posInSecs);
    }
}

/** Starts the audio player */
void DJAudioPlayer::start()
{
    transportSource.start();
}

/** Stops the audio player */
void DJAudioPlayer::stop()
{
    transportSource.stop();
}

/** Returns relative position of audio player */
double DJAudioPlayer::getPositionRelative()
{
    /** The relative position is obtained by dividing the current position by the length */
    return transportSource.getCurrentPosition() / transportSource.getLengthInSeconds();
}

//// START OF CODE I WROTE MYSELF ////
//// ADAPTED FROM DJAudioPlayer::getPositionRelative() ////

/** Returns current position of audio player in seconds */
double DJAudioPlayer::getPosition()
{
    return transportSource.getCurrentPosition();
}

/** Returns length of audio player in seconds */
double DJAudioPlayer::getLengthInSeconds()
{
    return transportSource.getLengthInSeconds();
}

//// END OF CODE I WROTE MYSELF ////
