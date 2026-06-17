#include "DeckGUI.h"

/** Constructor
* takes input pointer to an instance of DJAudioPlayer
* takes input reference to instance of AudioFormatManager and AudioThumbnailCache
* takes two juce::Colour inputs which represent two main colours of the deck */
DeckGUI::DeckGUI(DJAudioPlayer* _player,
                AudioFormatManager& formatManagerToUse,
                AudioThumbnailCache& cacheToUse, 
                Colour _colour, Colour _colour2)
                /** Storing input pointer to instance of DJAudioPlayer */
                : player(_player),
                /**Initializing waveformDisplay with input reference to instance
                * of AudioFormatManager and AudioThumbnailCache, and two theme colour inputs */
                waveformDisplay(formatManagerToUse, cacheToUse, _colour, _colour2), 

                //// START OF CODE I WROTE MYSELF ////

                /** Track is not playing initially
                * initializing playing and replaying to false */
                playing(false), replaying(false),
                /** Storing input theme colours of deck in local variables*/
                colour(_colour), colour2(_colour2)
                
                //// END OF CODE I WROTE MYSELF ////
{
    /** Adding components of the deck */
    addAndMakeVisible(volSlider);
    addAndMakeVisible(speedSlider);
    addAndMakeVisible(posSlider);

    //// START OF CODE I WROTE MYSELF ////

    addAndMakeVisible(volSliderLabel);
    addAndMakeVisible(speedSliderLabel);
    addAndMakeVisible(playingButton);
    addAndMakeVisible(moveForwardButton);
    addAndMakeVisible(moveBackwardButton);
    addAndMakeVisible(replayButton);
    addAndMakeVisible(waveformDisplay);
    addAndMakeVisible(cueList);

    //// END OF CODE I WROTE MYSELF ////
    
    /** Adding listeners to buttons and sliders*/
    volSlider.addListener(this);
    speedSlider.addListener(this);
    posSlider.addListener(this);

    //// START OF CODE I WROTE MYSELF ////

    playingButton.addListener(this);
    moveForwardButton.addListener(this);
    moveBackwardButton.addListener(this);
    replayButton.addListener(this);

    /** Setting the range and default values of sliders*/
    speedSlider.setRange(0.0, 5.0);
    speedSlider.setValue(1.0);
    volSlider.setRange(0.0, 1.0);
    volSlider.setValue(0.5);
    posSlider.setRange(0.0,1.0);

    //// END OF CODE I WROTE MYSELF ////

    /** Starting timer callbacks with an interval of 500 milliseconds*/
    startTimer(500);
}

/** Destructor */
DeckGUI::~DeckGUI()
{
    /** Stopping timer callbacks*/
    stopTimer();
}

/** Drawing code for this component
* takes input of graphic context */
void DeckGUI::paint (juce::Graphics& g)
{
    //// START OF CODE I WROTE MYSELF ////

    /** Setting the colour of the replay button to blue*/
    replayButton.setColour(TextButton::buttonColourId, Colours::blue);

    /** Setting the volume and speed sliders to have a rotary style*/
    volSlider.setSliderStyle(Slider::Rotary);
    speedSlider.setSliderStyle(Slider::Rotary);

    /** For the volume and speed sliders, setting the colour of the traversed region to red*/
    volSlider.setColour(Slider::rotarySliderFillColourId, Colours::red);
    speedSlider.setColour(Slider::rotarySliderFillColourId, Colours::red);
    
    /** For the volume and speed sliders, setting the colour of the thumb to red*/
    volSlider.setColour(Slider::thumbColourId, Colours::red);
    speedSlider.setColour(Slider::thumbColourId, Colours::red);

    /** For the volume and speed sliders, setting the outline colour to blue*/
    volSlider.setColour(Slider::rotarySliderOutlineColourId, Colours::blue);
    speedSlider.setColour(Slider::rotarySliderOutlineColourId, Colours::blue);

    /** Setting text box style for volume and speed sliders */
    volSlider.setTextBoxStyle(Slider::TextBoxBelow, false, 40, 15);
    speedSlider.setTextBoxStyle(Slider::TextBoxBelow, false, 40, 15);

    /** Setting text and justification for volume and speed slider labels */
    volSliderLabel.setText("Volume", dontSendNotification);
    volSliderLabel.setJustificationType(Justification::centred);
    speedSliderLabel.setText("Speed", dontSendNotification);
    speedSliderLabel.setJustificationType(Justification::centred);
    
    /** Setting style of position slider to linear horizontal*/
    posSlider.setSliderStyle(Slider::LinearHorizontal);

    /** Setting thumb colour of position slider to blue */
    posSlider.setColour(Slider::thumbColourId, Colours::blue);

    /** For position slider, setting colour of 
    traversed track region to theme colour "colour" */
    posSlider.setColour(Slider::trackColourId, colour);

    /** Setting background colour of position slider to theme colour "colour2" */
    posSlider.setColour(Slider::backgroundColourId, colour2);

    /** Setting text box style of position slider */
    posSlider.setTextBoxStyle(Slider::TextBoxBelow, false, 40, 15);
    
    /** Defining shape of playPath */
    playPath.addTriangle(0.0f, 0.0f, 0.0f, 20.0f, 20.0f, 10.0f);

    /** Defining shape of stopPath */
    stopPath.addRectangle(0.0f, 0.0f, 10.0f, 20.0f); 
    stopPath.addRectangle(20.0f, 0.0f, 10.0f, 20.0f); 

    /** Conditional statements set shape of playingButton 
    depending on whether the track is playing or not*/
    if (!playing)
    {
        playingButton.setShape(playPath, true, true, true);
    }
    else
    {
        playingButton.setShape(stopPath, true, true, true);
    }
    
    /** Defining shape of  moveForwardPath */
    moveForwardPath.addTriangle(0.0f, 0.0f, 0.0f, 20.0f, 20.0f, 10.0f);
    moveForwardPath.addTriangle(20.0f, 0.0f, 20.0f, 20.0f, 40.0f, 10.0f);

    /** Setting the shape of the moveForwardButton to the shape moveForwardPath*/
    moveForwardButton.setShape(moveForwardPath, true, true, true);
    
    /** Defining shape of  moveBackwardPath */
    moveBackwardPath.addTriangle(20.0f, 10.0f, 40.0f, 20.0f, 40.0f, 0.0f);
    moveBackwardPath.addTriangle(0.0f, 10.0f, 20.0f, 0.0f, 20.0f, 20.0f);

    /** Setting the shape of the moveBackwardButton to the shape moveBackwardPath*/
    moveBackwardButton.setShape(moveBackwardPath, true, true, true);  

    //// END OF CODE I WROTE MYSELF ////
}

//defines layout of child components when size changes
void DeckGUI::resized()
{
    //// START OF CODE I WROTE MYSELF ////

    /** rowH stores a tenth of the deck height,
        to help place elements according to ten rows */
    double rowH = getHeight() / 10;

    /** cueListWidth stores the width of the cues list */
    double cueListWidth = getWidth() / 10;

    /** Placing the list of cues in the left side of the deck, 
        occupying the deck height */
    cueList.setBounds(0, 0, cueListWidth, getHeight());

    /** Placing the waveform display to the right of the cue list, 
        occupying half of the deck height */
    waveformDisplay.setBounds(cueListWidth, 0, 9 * cueListWidth, rowH * 5);

    /** Placing the position slider below the waveform display,
        so it appearS to move along with the display */
    posSlider.setBounds(cueListWidth, rowH * 5, 9 * cueListWidth, rowH);

    /** Placing the rewind button, play button, and forward button 
        in a row below the position slider */
    playingButton.setBounds(getWidth()/2, rowH*6, getWidth()/15, rowH);
    moveForwardButton.setBounds(2*getWidth() / 3, rowH *6, getWidth() / 15, rowH);
    moveBackwardButton.setBounds(getWidth() / 3, rowH *6, getWidth() / 15, rowH);

    /** Placing the replay button below the play button */
    replayButton.setBounds(getWidth()/3, rowH*8, getWidth() / 3, rowH);
    
    /** diameter represents width and height of rotary sliders */
    double diameter = rowH * 4;

    /** Placing the volume and speed sliders */
    volSlider.setBounds(getWidth()- diameter, rowH*6, diameter, diameter);
    speedSlider.setBounds(cueListWidth, rowH * 6, diameter, diameter);

    /** Placing labels in the center of the volume and speed sliders */
    volSliderLabel.setBounds(getWidth() - 3*diameter/4, rowH * 7, diameter/2, rowH);
    speedSliderLabel.setBounds(cueListWidth +diameter/4, rowH * 7, diameter/2, rowH);

    //// END OF CODE I WROTE MYSELF ////
}

/** Event listeners for when buttons are clicked */
void DeckGUI::buttonClicked(Button* button)
{
    //// START OF CODE I WROTE MYSELF ////

    /** If playingButton is clicked, function playOrPause is called */
    if (button == &playingButton)
    {
        playOrPause();
    }
    /** If replayButton is clicked, function enableOrDisableReplay is called */
    if (button == &replayButton)
    {
        enableOrDisableReplay();
    }
    /** If moveForwardButton is clicked, function  moveForward is called */
    if (button == &moveForwardButton)
    {
        moveForward();
    } 
    /** If moveBackwardButton is clicked, function  moveBackward is called */
    if (button == &moveBackwardButton)
    {
        moveBackward();
    }

    //// END OF CODE I WROTE MYSELF ////
}

/** Event listeners for when sliders are adjusted */
void DeckGUI::sliderValueChanged(Slider* slider)
{
    /** If the volume slider is adjusted, 
    the audio players gain is set to the slider value */
    if (slider == &volSlider)
    {
        player->setGain(slider->getValue());
    }
    /** If the speed slider is adjusted,
    the audio players speed is set to the slider value */
    if (slider == &speedSlider)
    {
        player->setSpeed(slider->getValue());
    }
    /** If the position slider is adjusted,
    the audio players relative position is set to the slider value */
    if (slider == &posSlider)
    {
        player->setPositionRelative(slider->getValue());
    }
}

/** This function is invoked at intervals of 500 milliseconds
   * updates waveform, position slider, play button, audio player */
void DeckGUI::timerCallback()
{
    /** The relative position of the waveform display is set to the relative position of the audio player,
        so the playhead on the waveform appears at the updated position of the audio player */
    waveformDisplay.setPositionRelative(player->getPositionRelative());

    //// START OF CODE I WROTE MYSELF ////

    /** The cues in the waveform display are set to the relative cue positions from cueList,
     * so the waveform display shows updated cues */
    waveformDisplay.updateCues(cueList.relativeCuePositions);

    /** The value of the position slider is set to the relative position of the audio player,
       so the position slider thumb appears at the updated position of the audio player */
    posSlider.setValue(player->getPositionRelative());

    /** This function checks if the audio player position is at the end of the track
    * If replaying is enabled, it sets the audio player position back to 0.
    * If replaying is disabled, it calls pause to stop the player. */
    trackReachedEnd();

    //// END OF CODE I WROTE MYSELF ////
}

//// START OF CODE I WROTE MYSELF ////

/** This function takes an input URL and loads it into the deck */
void DeckGUI::fileFromPlaylist(URL inputURL)
{
    /** The track is paused when a new track is loaded */
    pause();

    /** All cues are cleared from the cueList component,
    * as the new track will have its own cues */
    cueList.clearCues();

    /** The URL is loaded into the audio player */
    player->loadURL( inputURL );

    /** The URL is loaded into the waveformDisplay component */
    waveformDisplay.loadURL( inputURL );
}

/** pauses the track */
void DeckGUI::pause()
{
    /** stops the audio player */
    player->stop();
    /**  sets playing to false */
    playing = false;
    /**  repaints play button so it shows the paused shape */
    playingButton.repaint();
}

/** plays the track */
void DeckGUI::play()
{
    /** starts the audio player */
    player->start();
    /**  sets playing to true */
    playing = true;
    /**  repaints play button so it shows the playing shape */
    playingButton.repaint();
}

/** This function is called by buttonClicked when playingButton is clicked */
void DeckGUI::playOrPause()
{
    /** If playing is false, it calls function play. */
    if (!playing)
    {
        play();
    }
    /** Otherwise, it calls function pause. */
    else
    {
        pause();
    }
}

/** This function is called by buttonClicked when replayButton is clicked
* It enables/disables replay */
void DeckGUI::enableOrDisableReplay()
{
    /** If replaying is disabled */
    if (!replaying)
    {
        /** The text on replayButton shows that its replaying */
        replayButton.setButtonText("REPLAYING");
    }
    else
    {
        /** The text on replayButton shows that its not replaying */
        replayButton.setButtonText("NOT REPLAYING");
    }
    /** The boolean replaying is reversed */
    replaying = !replaying;
}

/** This function is called by buttonClicked when moveForwardButton is clicked
* It moves audio player 3 seconds forward */
void DeckGUI::moveForward()
{
    /** If 3 added to the position of the audio player does not exceed the length of the track */
    if (player->getPosition() + 3 < player->getLengthInSeconds())
    {
        /** The position of the audio player is set to the audio player position plus 3 */
        player->setPosition(player->getPosition() + 3);
    }
    /** If 3 added to the position of the audio player exceeds the length of the track */
    else
    {
        /** The position of the audio player is set to the length of the track */
        player->setPosition(player->getLengthInSeconds());
    }
}

/** This function is called by buttonClicked when moveBackwardButton is clicked
* It moves audio player 3 seconds backward */
void DeckGUI::moveBackward()
{
    /** If 3 subtracted from the position of the audio player is not less than 0 */
    if (player->getPosition() - 3 > 0)
    {
        /** The position of the audio player is set to the audio player position minus 3 */
        player->setPosition(player->getPosition() - 3);
    }
    /** If 3 subtracted from the position of the audio player is less than 0 */
    else
    {
        /** The position of the audio player is set to 0 */
        player->setPosition(0);
    }
}

/** This function is called by timerCallback,
* It updates the player if it has reached the end of the track */
void DeckGUI::trackReachedEnd()
{
    /** If the player has reached the end of the track */
    if (player->getPositionRelative() >= 1)
    {
        /** If replaying is disabled */
        if (!replaying)
        {
            /** Pausing the track */
            pause();
        }
        /** If replaying is enabled */
        else
        {
            /** The position of the audio player is set back to 0 */
            player->setPosition(0.0);
            /** Playing the track */
            play();
        }
    }
}

//// END OF CODE I WROTE MYSELF ////

