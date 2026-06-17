#pragma once

#include <JuceHeader.h>
#include "DeckGUI.h"
#include <vector>
using namespace juce;

//==============================================================================
/** The class PlaylistComponent creates playlist components 
* It inherits from class TableListBoxModel to create and manage 
* a table containing list of tracks. 
* It inherits from class Button::Listener for buttons to add tracks and delete tracks.
* Also inherits from class TextEditor::Listener to implement a text box to search tracks. 
* Handles loading a track to a deck when a cell is clicked
* Takes two files as input containing track names and track URLs
* This class contains methods to load tracks and save tracks to the files */
class PlaylistComponent  : public juce::Component,
                            public TableListBoxModel,
                            public Button::Listener,
                            public TextEditor::Listener
{
public:
    /** Constructor
    * takes input pointer to an instance of DeckGUI
    * Takes two text files as input containing playlist track names and URLs
    * Takes two juce::Colour inputs which represent two main colours of the playlist 
    * Initializer list stores inputs in private variables
    * The constructor passes the files to loadPlaylist(), to load track names and URLs to private vectors
    * The constructor also adds child components to the GUI, and adds listeners */
    PlaylistComponent(
                    //// START OF CODE I WROTE MYSELF ////

                    DeckGUI* deckGUI, 
                    File file, File URLfile, 
                    Colour colour, Colour colour2);

                    //// END OF CODE I WROTE MYSELF ////

    /** Destructor 
    * Saves the playlist track names and URLs to text files */
    ~PlaylistComponent() override;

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

    /** When the table is updated, this function creates/updates custom 
    components for delete buttons to be contained in cells.
    * Takes input of row index and column id of the cell which will contain the component.
    * Also takes input boolean representing if the row is selected.
    * The input existingComponentToUpdate represents the custom component to be created/updated */
    Component* refreshComponentForCell(int rowNumber,
                                                int columnId,
                                                bool isRowSelected,
                                                Component* existingComponentToUpdate) override;

    /** Event listener function for when a button is clicked
    * Handles the button which adds tracks to the playlist
    * takes input pointer to the clicked button */
    void buttonClicked(Button* button) override;

    //// START OF CODE I WROTE MYSELF ////

    /** Event listener function for when a cell is clicked 
    * Takes input of row index, column id, and information about the mouse event
    * Loads the playlist track corresponding to that cell to the deck */
    void cellClicked(int rowNumber, int columnId, const MouseEvent&) override;

    /** Event listener function for when the search box text is changed
    * The matching tracks are cleared
    * A loop iterates over all tracks
    * If a track contains the searched string, 
    it is added to the matching tracks
    * Finally, the table is updated to display the matched tracks */
    void textEditorTextChanged(TextEditor& ) override;

    //// END OF CODE I WROTE MYSELF ////

private:
    /** Creating a dialog to choose a file */
    juce::FileChooser chooser{ "Select a track to add..." };

    /** Creating a table component to store playlist*/
    TableListBox tableComponent;

    //// START OF CODE I WROTE MYSELF ////

    /** Creating a text editor to search the playlist */
    TextEditor searchPlaylist;

    /** Creating a button to add tracks to the playlist */
    TextButton addButton{ "Add" };

    /** vector of strings to store names of all tracks*/
    std::vector<String> allTrackNames;

    /** vector of URLs to store URLs of all tracks*/
    std::vector<URL> allTrackURLs;

    /** vector of strings to store names of searched tracks 
    * Initally equal to allTrackNames, filtered according to search query */
    std::vector<String> matchingTrackNames;

    /** vector fo strings to store URLs of searched tracks 
    * Initally equal to allTrackURLs, filtered according to search query */
    std::vector<URL> matchingTrackURLs;

    /** variables to store theme colours of playlist */
    Colour colour;
    Colour colour2;

    /** variable to store input pointer to instance of DeckGUI */
    DeckGUI* deckGUI;

    /** variables to store input files containing track names and URLs */
    File file;
    File URLfile;

    /** This function writes all the track names from private vector allTrackNames to an input file
    * It also writes all the track URLS from private vector allTrackURLs to another input file
    * This function is called in the class destructor to persistently save the playlist */
    void savePlaylist(const File& trackNamesFile, const File& trackURLsFile);

    /** This function takes an input file containing saved track names and loads playlist track names from it
    * Additionally, it takes an input file containing saved track URLs and loads playlist URLs from it
    * This function is called in the class constructor to load the previously saved playlist */
    void loadPlaylist(const File& trackNamesFile, const File& trackURLsFile);

    /** Removes a track from the playlist, 
    by removing elements at the input index from vectors 
    allTrackNames, allTrackURLs, matchingTrackNames, matchingTrackURLs */
    void removeTrack(int index);

    /** Adds a track to the playlist
    * Takes input track name and adds it to vectors allTrackNames and matchingTrackNames
    * Takes input track URL and adds it to vectors allTrackURLs and matchingTrackURLs */
    void PlaylistComponent::addTrack(String trackName, URL trackURL);

    /** Takes input string file name
    * Returns true if the playlist contains the track, false otherwise */
    bool checkFileRepeat(String fileName);

    /** Takes an input file, creates an input stream to read from the file
    * Extracts a string from each line of the file and pushes it to a vector
    * Returns the vector */
    std::vector<String> extractFileContentsToVector(File file);

    //// END OF CODE I WROTE MYSELF ////

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PlaylistComponent)
};
