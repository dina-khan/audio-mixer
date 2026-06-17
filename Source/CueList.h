#pragma once

#include <JuceHeader.h>
#include <vector>
#include "DJAudioPlayer.h"
using namespace juce;

//==============================================================================

//// START OF CODE I WROTE MYSELF ////
//// TAKING INSPIRATION FROM THE PLAYLIST CLASS ////

/** The class cueList creates a component that represents and manages cues
* Inherits from class TableListBoxModel to create and manage 
a table containing a list of cue positions. 
* It inherits from class Button::Listener for buttons to add cues and delete cues.
* It takes a reference to the DJAudioPlayer as input.
* When a cell is clicked, an event listener controls the 
audio player reference to skip to the cue corresponding to the cell. */
class CueList  : public juce::Component,
                public TableListBoxModel,
                public Button::Listener
{
public:
    /** Constructor
    * Takes input pointer to an instance of DJAudioPlayer
    * Stores input in private variable
    * Makes child components visible and adds a listener to the add button */
    CueList(DJAudioPlayer* player);

    /** Destructor */
    ~CueList() override;

    /** Overriding this function to draw the component
    * Takes input of graphic context */
    void paint (juce::Graphics&) override;

    /** Defines layout of child components when size changes */
    void resized() override;

    /** Gets amount of rows in table */
    int getNumRows() override;

    /** Paints row backgrounds in table
    * Takes inputs of row index, row width, row height,
    and a boolean representing if the row is selected */
    void paintRowBackground(Graphics&,
        int rowNumber,
        int width,
        int height,
        bool rowIsSelected) override;

    /** Draws table cells
    * Takes inputs of row index, column id, cell width, cell height,
    and a boolean representing if the row is selected */
    void paintCell(Graphics&,
        int rowNumber,
        int columnId,
        int width,
        int height,
        bool rowIsSelected) override;

    /** Event listener function for when a cell is clicked
    * Takes input of row index, column id, and information about the mouse event
    * Makes the audio player move to cue stored in that cell */
    void cellClicked(int rowNumber, int columnId, const MouseEvent&) override;

    /** Event listener function for when a button is clicked
    * Handles the button which adds cues to the list
    * takes input pointer to the clicked button */
    void buttonClicked(Button* button) override;

    /** When the table is updated, this function creates/updates custom
    components for delete buttons to be contained in cells.
    * Takes input of row index and column id of the cell which will contain the component.
    * Also takes input boolean representing if the row is selected.
    * The input existingComponentToUpdate represents the custom component to be created/updated */
    Component* refreshComponentForCell(int rowNumber,
        int columnId,
        bool isRowSelected,
        Component* existingComponentToUpdate) override;

    /** Vector of doubles to store relative cued positions of the track
    *(relative positions are useful for the audio player and waveform display) */
    std::vector<double> relativeCuePositions;

    /** This function clears all cues vectors
    relativeCuePositions and cuePositions
    and updates the table */
    void clearCues();

private:
    /** variable to store pointer to instance of DJAudioPlayer */
    DJAudioPlayer* player;

    /** creating a table to store list of cues */
    TableListBox listCues;

    /** creating a button to add cues to the list */
    TextButton addCueButton{ "+" };

    /** removes elements at the input index from 
    vectors cuePositions and relativeCuePositions */
    void removeCuePosition(int index);

    /** adds the current position and relative position of the audio player
    to the vector cuePositions and relativeCuePositions respectively */
    void insertCuePosition();

    /** vector of doubles to store absolute cued positions of the track
    * (useful for printing cues to the table) */
    std::vector<double> cuePositions;
    
    //// END OF CODE I WROTE MYSELF ////

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CueList)
};
