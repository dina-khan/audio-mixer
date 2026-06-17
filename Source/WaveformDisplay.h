#pragma once

#include <JuceHeader.h>
using namespace juce;

//==============================================================================
/** The WaveformDisplay class creates a component to display a waveform 
    with a playhead and cues.
* Inherits from class ChangeListener to repaint the waveform when the audio file changes */
class WaveformDisplay  : public juce::Component,
                        public ChangeListener
{
public:
    /** Constructor
    * takes input reference to instance of AudioFormatManager and AudioThumbnailCache
    * takes two juce::Colour inputs which represent two theme colours of the waveform display */
    WaveformDisplay(AudioFormatManager& formatManagerToUse,
                    AudioThumbnailCache& cacheToUse, 
                    Colour colour, Colour colour2);

    /** Destructor */
    ~WaveformDisplay() override;

    /**overriding this function to draw the component
    * takes input of graphic context */
    void paint (juce::Graphics&) override;

    /** Defines layout of child components when size changes */
    void resized() override;

    /** Function that is called when a change is detected, when the audio file changes 
    * takes an input pointer to source of the change */
    void changeListenerCallback(ChangeBroadcaster* source) override;

    /** takes an input URL of an audio file
    * loads the audio file ands makes it the source of the waveform */
    void loadURL(URL audioURL);

    /** This function is called by DeckGUI with an input 
        representing the position of the audio player
    * It sets position of the playhead to the input position,
    * so the playhead appears at the audio player position */
    void setPositionRelative(double pos);

    //// START OF CODE I WROTE MYSELF ////

    /** This function is called by DeckGUI with an input 
        vector of doubles representing relative cue positions.
    * It sets the private vector cues to the input vector, 
        and repaints the waveform to display updated cue positions */
    void updateCues(std::vector<double> _cues);

    //// END OF CODE I WROTE MYSELF ////

private:
    /** Creating an audio thumbnail */
    AudioThumbnail audioThumb;

    /** boolean variable representing if a file is loaded*/
    bool fileLoaded;

    /** position of the playhead */
    double position;

    //// START OF CODE I WROTE MYSELF ////

    /** vector of doubles containing relative cue positions */
    std::vector<double> cues;

    /** variables to store two theme colours*/
    Colour colour;
    Colour colour2;

    //// END OF CODE I WROTE MYSELF ////

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (WaveformDisplay)
};
