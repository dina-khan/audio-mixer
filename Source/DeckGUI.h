#pragma once

#include <JuceHeader.h>
#include "DJAudioPlayer.h"
#include "WaveformDisplay.h"
#include "CueList.h"
using namespace juce;

//==============================================================================
/** The DeckGUI class creates a deck component.
* Inherits from class Button::Listener to provide functionality to
  buttons for playing/stopping, rewinding, forwarding, replaying audio tracks.
* Inherits from class Slider::Listener to provide functionality to 
  volume, speed and position controls.
* Inherits from class Timer to repeatedly update the deck */
class DeckGUI  : public juce::Component,
                public Button::Listener,
                public Slider::Listener,
                public Timer
{
public:
    /** Constructor
    * takes input pointer to an instance of DJAudioPlayer
    * takes input reference to instance of AudioFormatManager and AudioThumbnailCache
    * takes two juce::Colour inputs which represent two main colours of the deck */
    DeckGUI(DJAudioPlayer* player,
        AudioFormatManager & formatManagerToUse,
        AudioThumbnailCache & cacheToUse, 

        //// START OF CODE I WROTE MYSELF ////

        Colour colour, Colour colour2);

        //// END OF CODE I WROTE MYSELF ////

    /** Destructor */
    ~DeckGUI() override;

    /**overriding this function to draw the component
    * takes input of graphic context */
    void paint (juce::Graphics&) override;

    /** Defines layout of child components when size changes */
    void resized() override;

    /** event listener function for when a button is clicked
    * handles buttons for playing/stopping, replaying, forwarding, rewinding 
    * takes input pointer to the clicked button */
    void buttonClicked(juce::Button*) override;

    /** event listener function for when a sliders value changes
    * handles sliders for volume, speed and position
    * takes input pointer to the adjusted slider */
    void sliderValueChanged(Slider* slider);

    //// START OF CODE I WROTE MYSELF ////

    /** This function is called by the playlist component, takes an input URL
    * loads the corresponding track into the audio player and waveform display
    * also stops the play button and clears cues for the new track */
    void fileFromPlaylist(URL chosenFile);

    //// END OF CODE I WROTE MYSELF ////

    /** This function is invoked repeatedly 
    * updates waveform, position slider, play button, audio player*/
    void timerCallback() override;

    

private:
    /** variable to store pointer to instance of DJAudioPlayer */
    DJAudioPlayer* player;

    /** Creating a slider to control volume */
    Slider volSlider;

    /** Creating a slider to control speed */
    Slider speedSlider;

    /** Creating a slider to control position*/
    Slider posSlider;

    //// START OF CODE I WROTE MYSELF ////

    /** Creating a label for the volume slider */
    Label volSliderLabel;

    /** Creating a label for the speed slider */
    Label speedSliderLabel;

    /** variables to store input theme colours of the deck */
    Colour colour;
    Colour colour2;

    /** Create a CueList component to manage cues in the deck
    * passing input pointer to instance of DJAudioPlayer */
    CueList cueList { player };

    /** Creating a WaveformDisplay component in the deck */
    WaveformDisplay waveformDisplay;

    /** Creating a button to enable/disable track replay */
    TextButton replayButton{ "NOT REPLAYING" };

    /** boolean variable represents if track replaying/looping is enabled or not */
    bool replaying;

    /** This function is called by buttonClicked when replayButton is clicked
    * It changes the text on replayButton and reverses the value of replaying */
    void enableOrDisableReplay();

    /** Creating a button to play/pause the track 
    * Using ShapeButton to to represent the button through a shape */
    ShapeButton playingButton{ "Play/Pause", juce::Colours::blue,
                            juce::Colours::white, juce::Colours::red };

    /** Path to represent shape of playingButton when it is paused */
    juce::Path stopPath;

    /** Path to represent shape of playingButton when it is playing */
    juce::Path playPath;

    /** boolean variable represents if track is currently playing or not */
    bool playing;

    /** starts the audio player, sets playing to true
    * repaints play button so it shows the playing shape */
    void play();

    /** stops the audio player, sets playing to false
    * repaints play button so it shows the paused shape */
    void pause();

    /** This function is called by buttonClicked when playingButton is clicked
    * If playing is false, it calls function play.
    * Otherwise, it calls function pause. */
    void playOrPause();

    /** Creating a button to fast forward 3 seconds on the track
    * Using ShapeButton to to represent the button through a shape */
    ShapeButton moveForwardButton{ "Move Forward", juce::Colours::blue, 
                                juce::Colours::white, juce::Colours::red };

    /** Path to represent shape of moveBackwardButton*/
    juce::Path moveForwardPath;

    /** This function is called by buttonClicked when moveForwardButton is clicked
    * It controls the pointer to instance of DJAudioPlayer to move 3 seconds forward */
    void moveForward();

    /** Creating a button to move backward 3 seconds on the track
    * Using ShapeButton to to represent the button through a shape */
    ShapeButton moveBackwardButton{ "Move Backward", juce::Colours::blue,
                                juce::Colours::white, juce::Colours::red };

    /** Path to represent shape of moveForwardButton*/
    juce::Path moveBackwardPath;

    /** This function is called by buttonClicked when moveBackward is clicked
    * It controls the pointer to instance of DJAudioPlayer to move 3 seconds backward */
    void moveBackward();

    /** This function is called by timerCallback
    * It checks if the audio player position is at the end of the track
    * If replaying is enabled, it sets the audio player position back to 0.
    * If replaying is disabled, it calls pause to stop the player. */
    void trackReachedEnd();

    //// END OF CODE I WROTE MYSELF ////

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DeckGUI);
};
