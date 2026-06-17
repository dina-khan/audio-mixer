#include "MainComponent.h"

//==============================================================================
/** Constructor for MainComponent */
MainComponent::MainComponent()
{
    setSize (800, 600);

    if (juce::RuntimePermissions::isRequired (juce::RuntimePermissions::recordAudio)
        && ! juce::RuntimePermissions::isGranted (juce::RuntimePermissions::recordAudio))
    {
        juce::RuntimePermissions::request (juce::RuntimePermissions::recordAudio,
                                           [&] (bool granted) { setAudioChannels (granted ? 2 : 0, 2); });
    }
    else
    {
        setAudioChannels (0, 2);
    }
    /** Adding the deck components and playlist components */
    addAndMakeVisible(DeckGUI1);
    addAndMakeVisible(DeckGUI2);
    addAndMakeVisible(playlistComponent);
    addAndMakeVisible(playlistComponent2);

    /** Registering basic formats */
    formatManager.registerBasicFormats();
}

/** Destructor for MainComponent */
MainComponent::~MainComponent()
{
    // This shuts down the audio device and clears the audio source.
    shutdownAudio();
}

/** Prepares to play the audio,
* takes input of the number of samples expected per block, and sample rate of the output */
void MainComponent::prepareToPlay (int samplesPerBlockExpected, double sampleRate)
{
    /** Calls prepareToPlay on the two instances of DJAudioPlayer */
    player1.prepareToPlay(samplesPerBlockExpected,sampleRate);
    player2.prepareToPlay(samplesPerBlockExpected,sampleRate);

    /** Mixes audio sources */
    mixerSource.prepareToPlay(samplesPerBlockExpected,sampleRate);
    mixerSource.addInputSource(&player1, false);
    mixerSource.addInputSource(&player2, false);
}

/** This function is called to get the next block of audio,
* takes input reference to buffer which will be filled */
void MainComponent::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    mixerSource.getNextAudioBlock(bufferToFill);
}

/** Frees unrequired resources */
void MainComponent::releaseResources()
{
    player1.releaseResources();
    player2.releaseResources();
    mixerSource.releaseResources();
}

/** Painting the main component, takes input of graphic context */
void MainComponent::paint (juce::Graphics& g)
{

    g.fillAll (juce::Colours::black);

}

/** Defines layout of child components when size changes */
void MainComponent::resized()
{

    /** Each deck occupies half of the height, and three quarters of the width */
    DeckGUI1.setBounds(0, 0, 3 * getWidth() / 4, getHeight()/2);
    DeckGUI2.setBounds(0, getHeight()/2 , 3 * getWidth() / 4, getHeight()/2);

    /** Each playlist occupies half of the height, and a quarter of the width 
    * The playlist components are placed to the right of their corresponding decks */
    playlistComponent.setBounds(3 * getWidth() / 4, 0, getWidth() / 4, getHeight() / 2);
    playlistComponent2.setBounds(3 * getWidth() / 4, getHeight() / 2, getWidth() / 4, getHeight() / 2);

}
