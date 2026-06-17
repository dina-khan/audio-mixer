#include "WaveformDisplay.h"

 /** Constructor
* takes input reference to instance of AudioFormatManager and AudioThumbnailCache
* takes two juce::Colour inputs which represent two theme colours of the waveform display */
WaveformDisplay::WaveformDisplay(AudioFormatManager& formatManagerToUse,
    AudioThumbnailCache& cacheToUse, Colour _colour, Colour _colour2) :
    /** Initializing the audio thumbnail */
    audioThumb(1000, formatManagerToUse, cacheToUse),
    /** Initially, no file is loaded*/
    fileLoaded(false),
    /** Initializing the playhead position to 0 */
    position(0),

    //// START OF CODE I WROTE MYSELF ////

    /** Storing input theme colours in local variables */
    colour(_colour), colour2(_colour2)

    //// END OF CODE I WROTE MYSELF ////
{
    /** adding a change listener */
    audioThumb.addChangeListener(this);
}

/** Destructor */
WaveformDisplay::~WaveformDisplay()
{
}

void WaveformDisplay::paint (juce::Graphics& g)
{
    //// START OF CODE I WROTE MYSELF ////

    /** Setting the background colour to the second theme colour */
    g.fillAll (colour2);   

    //// END OF CODE I WROTE MYSELF ////

    /** If a file has been loaded */
    if (fileLoaded)
    {
        //// START OF CODE I WROTE MYSELF ////

        /** Setting the colour of the waveform to the first theme colour */
        g.setColour(colour);

        //// END OF CODE I WROTE MYSELF ////

        /** Drawing the waveform */
        audioThumb.drawChannel(g,
                                getLocalBounds(),
                                0,
                                audioThumb.getTotalLength(),
                                0,
                                1.0f);

        //// START OF CODE I WROTE MYSELF ////

        /** For loop iterates over all cues */
        for (unsigned int i = 0; i < cues.size(); ++i)
        {
            /** Setting the colour of cues to red */ 
            g.setColour(juce::Colours::red);
            /** Drawing a rectangle to represent each cue */
            g.drawRect(cues[i] * getWidth(), 0, 2, getHeight());
        }

        /** Setting the colour of the playhead to black */
        g.setColour(Colours::black);
        /** Drawing a rectangle to represent the playhead */
        g.drawRect(position * getWidth(), 0, 2, getHeight());

        //// END OF CODE I WROTE MYSELF ////
    }
    /** If a file has not been loaded yet */
    else
    {
        //// START OF CODE I WROTE MYSELF ////

        /** Drawing text to instruct the user to select a file from the playlist */
        g.setFont(15.0f);
        g.setColour(colour);
        g.drawText("Click on a track from the playlist", getLocalBounds(),
            juce::Justification::centred, true);  

        //// END OF CODE I WROTE MYSELF ////
    }
}

void WaveformDisplay::resized()
{
}

/** takes an input URL of an audio file
* loads the audio file ands makes it the source of the waveform */
void WaveformDisplay::loadURL(URL audioURL)
{
    /** Clearing the thumbnail */
    audioThumb.clear();
    /** Setting the source of the thumbnail to the file */
    fileLoaded = audioThumb.setSource(new URLInputSource(audioURL));
}

/** Function that is called when a change is detected, when the audio file changes
    * takes an input pointer to source of the change */
void WaveformDisplay::changeListenerCallback(ChangeBroadcaster* source)
{
    /** Repainting the waveform to reflect the change */
    repaint();
}

/** This function sets position of the playhead to the input position */
void WaveformDisplay::setPositionRelative(double pos)
{
    /** If the playhead is not at the input position*/
    if (pos != position)
    {
        /** The playhead position is set to the input position*/
        position = pos;
        /** Repainting the waveform so the playhead appears at the new position*/
        repaint();
    }
    
}

//// START OF CODE I WROTE MYSELF ////

/** This function sets the private vector of cues to the input vector,
    and repaints the waveform to display updated cue positions */
void WaveformDisplay::updateCues(std::vector<double> _cues)
{
    /** Setting private vector of cues to input vector*/
    cues = _cues;
    /** Repainting waveform to show updates to cues */
    repaint();
}

//// END OF CODE I WROTE MYSELF ////
