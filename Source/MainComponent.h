#pragma once

#include <JuceHeader.h>
#include "DJAudioPlayer.h"
#include "DeckGUI.h"
#include "PlaylistComponent.h"
using namespace juce;

//==============================================================================
/** MainComponent represents the DJ application.
It instantiates two DeckGUI components for two decks
It also creates an instance of PlaylistComponent corresponding to each deck */
class MainComponent  : public juce::AudioAppComponent
{
public:
    /** Constructor for MainComponent */
    MainComponent();

    /** Destructor for MainComponent */
    ~MainComponent() override;

    /** Prepares to play the audio,
    * takes input of the number of samples expected per block, and sample rate of the output */
    void prepareToPlay (int samplesPerBlockExpected, double sampleRate) override;

    /** This function is called to get the next block of audio,
    * takes input reference to buffer which will be filled */
    void getNextAudioBlock (const juce::AudioSourceChannelInfo& bufferToFill) override;

    /** Frees unrequired resources */
    void releaseResources() override;

    /** Overriding this function to draw the MainComponent
    * takes input of graphic context */
    void paint (juce::Graphics& g) override;

    /** Defines layout of child components when size changes */
    void resized() override;

private:
    /** Creating an AudioFormatManager object, to open files of different formats */
    AudioFormatManager formatManager;

    /** Creating an audio thumbnail cache*/
    AudioThumbnailCache thumbCache{ 100 };

    /** Creating an instance of DJAudioPlayer, passing input formatManager */
    DJAudioPlayer player1{ formatManager };

    /** Creating an instance of the DeckGUI class to represent the first deck
    * passing input pointer to instance of DJAudioPlayer,
    * passing input of formatManager and thumbCache,
    * passing input theme colours chartreuse and blueviolet */
    DeckGUI DeckGUI1{ &player1 , formatManager, thumbCache, 

                    //// START OF CODE I WROTE MYSELF ////

                    Colours::chartreuse, Colours::blueviolet };

                    //// END OF CODE I WROTE MYSELF ////

    /** Creating an instance of DJAudioPlayer, passing input formatManager */
    DJAudioPlayer player2{ formatManager };

    /** Creating an instance of the DeckGUI class to represent the second deck
    * passing input pointer to instance of DJAudioPlayer,
    * passing input of formatManager and thumbCache,
    * passing input theme colours blueviolet and chartreuse */
    DeckGUI DeckGUI2{ &player2 , formatManager, thumbCache, 

                    //// START OF CODE I WROTE MYSELF ////

                    Colours::blueviolet, Colours::chartreuse };

                    //// END OF CODE I WROTE MYSELF ////

    /** Creating a mixer source to mix output of two audio players */
    MixerAudioSource mixerSource;

    //// START OF CODE I WROTE MYSELF ////

    /** Storing a file called "playlist.txt" from the users desktop directory.
    * This file is for persistently saving track names for the playlist corresponding to the first deck */
    File file = File::getSpecialLocation(File::userDesktopDirectory).getChildFile("playlist.txt");

    /** Storing a file called "playlistURLs.txt" from the users desktop directory.
    * This file is for persistently saving track URLs for the playlist corresponding to the first deck */
    File URLfile = File::getSpecialLocation(File::userDesktopDirectory).getChildFile("playlistURLs.txt");

    /** Creating an instance of playlistComponent,
    * Passing input pointer to an instance of DeckGUI representing the first deck
    * Passing input files containing playlist track names and playlist track URLs 
    * Passing input theme colours chartreuse and blueviolet*/
    PlaylistComponent playlistComponent{&DeckGUI1 , file, URLfile, Colours::chartreuse, Colours::blueviolet };

    /** Storing a file called "playlist2.txt" from the users desktop directory.
    * This file is for persistently saving track names for the playlist corresponding to the second deck */
    File file2 = File::getSpecialLocation(juce::File::userDesktopDirectory).getChildFile("playlist2.txt");

    /** Storing a file called "playlistURLs2.txt" from the users desktop directory.
    * This file is for persistently saving track URLs for the playlist corresponding to the second deck */
    File URLfile2 = File::getSpecialLocation(juce::File::userDesktopDirectory).getChildFile("playlistURLs2.txt");

    /** Creating an instance of playlistComponent,
    * Passing input pointer to an instance of DeckGUI representing the second deck
    * Passing input files containing playlist track names and playlist track URLs
    * Passing input theme colours blueviolet and chartreuse */
    PlaylistComponent playlistComponent2{ &DeckGUI2 , file2, URLfile2, Colours::blueviolet, Colours::chartreuse };

    //// END OF CODE I WROTE MYSELF ////

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainComponent)
};