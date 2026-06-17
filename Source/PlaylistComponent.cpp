#include "PlaylistComponent.h"

//==============================================================================
/** Constructor
* takes input pointer to an instance of DeckGUI
* Takes two text files as input containing playlist track names and URLs
* Takes two juce::Colour inputs which represent two main colours of the playlist 
* Initializer list stores inputs in private variables
* The constructor passes the files to loadPlaylist(), to load track names and URLs to private vectors
* The constructor also adds child components to the GUI, and adds listeners
*/
PlaylistComponent::PlaylistComponent (
                                    //// START OF CODE I WROTE MYSELF ////

                                    DeckGUI* deckGUI, 
                                    File file, File URLfile, 
                                    Colour _colour, Colour _colour2)
                                    /** Storing pointer to instance of DeckGUI */
                                    : deckGUI(deckGUI), 
                                    /** Storing input files in private variables */
                                    file(file), URLfile(URLfile), 
                                    /** Storing input theme colours in private variables */
                                    colour(_colour), colour2(_colour2)

                                    //// END OF CODE I WROTE MYSELF ////
{
    //// START OF CODE I WROTE MYSELF ////

    /** Extracts track names from input file to vector allTrackNames
    * Extracts track URLs from second input file to vector allTrackURLs */
    loadPlaylist(file, URLfile);

    /** Initially, matchingTrackNames contains all track names 
        and matchingTrackURLs contains all track URLs. 
    *These vectors will be filtered later if a track name is searched */
    matchingTrackNames = allTrackNames;
    matchingTrackURLs = allTrackURLs;

    /** Creating a column in the table to display track names */
    tableComponent.getHeader().addColumn("Playlist tracks",1,150);
    /** Creating a column in the table to contain delete buttons for all tracks */
    tableComponent.getHeader().addColumn("",2,50);

    tableComponent.setModel(this);

    /** Adding the table element, add button, and text editor for searching */
    addAndMakeVisible(tableComponent);
    addAndMakeVisible(addButton);
    addAndMakeVisible(searchPlaylist);

    /** Adding event listeners to the text editor and add button */
    searchPlaylist.addListener(this);
    addButton.addListener(this);

    //// END OF CODE I WROTE MYSELF ////
}

/** Destructor 
* Saves playlist track names and URLs to text files
*/
PlaylistComponent::~PlaylistComponent()
{
    //// START OF CODE I WROTE MYSELF ////

    /** Saving the playlist tracks and URLs to the respective text files
        so it can be loaded the next time the application starts */
    savePlaylist(file, URLfile);

    //// END OF CODE I WROTE MYSELF ////
}

/** Drawing the playlist component
* Takes input of graphic context */
void PlaylistComponent::paint (juce::Graphics& g)
{
    //// START OF CODE I WROTE MYSELF ////

    /** Placeholder text for searching text editor */
    searchPlaylist.setTextToShowWhenEmpty("Search playlist", Colours::white);

    /** Setting the colours of elements */
    searchPlaylist.setColour(TextEditor::backgroundColourId, Colours::black);
    addButton.setColour(TextButton::buttonColourId, Colours::black);
    tableComponent.getHeader().setColour(TableHeaderComponent::backgroundColourId, colour);
    tableComponent.setColour(TableListBox::backgroundColourId, Colours::black);

    //// END OF CODE I WROTE MYSELF ////
}

/** Defines layout of child components when size changes */
void PlaylistComponent::resized()
{
    //// START OF CODE I WROTE MYSELF ////

    /** rowH stores a fifth of the playlist height,
        to help place elements according to five rows */
    double rowH = getHeight() / 5;

    searchPlaylist.setBounds(0, 0, getWidth(), rowH);
    tableComponent.setBounds(0, rowH, getWidth(), 3* rowH);
    addButton.setBounds(0, 4 * rowH, getWidth(), rowH);

    //// END OF CODE I WROTE MYSELF ////
}

/** gets number of rows in table */
int PlaylistComponent::getNumRows()
{
    //// START OF CODE I WROTE MYSELF ////

    /** setting number of rows to number of matching tracks */
    return matchingTrackNames.size();

    //// END OF CODE I WROTE MYSELF ////
}

/** paints table row backgrounds */
void PlaylistComponent::paintRowBackground(Graphics& g,
    int rowNumber,
    int width,
    int height,
    bool rowIsSelected)
{
    //// START OF CODE I WROTE MYSELF ////

    /** conditional statements set the row background colour */
    /** to the first theme colour if selected, and the second theme colour otherwise */
    if (rowIsSelected)
    {
        g.fillAll(colour);
    }
    else
    {
        g.fillAll(colour2);
    }

    //// END OF CODE I WROTE MYSELF ////
}

/** paints table cells */
void PlaylistComponent::paintCell(Graphics& g,
    int rowNumber,
    int columnId,
    int width,
    int height,
    bool rowIsSelected)
{
    //// START OF CODE I WROTE MYSELF ////

    /** For each cell, the track name at index rowNumber in matchingTrackNames is drawn */
    g.drawText(matchingTrackNames[rowNumber], 2, 0, width, height, Justification::centredLeft, true);

    //// END OF CODE I WROTE MYSELF ////
}

//// START OF CODE I WROTE MYSELF ////

/** When a cell is clicked, the track represented by that cell is loaded to the deck */
void PlaylistComponent::cellClicked(int rowNumber, int columnId, const MouseEvent&)
{
    /** Controlling the pointer to instance of DeckGUI
    * Calling its method fileFromPlaylist 
    * Passing input URL at index rowNumber in matchingTrackURLs .
    * The file corresponding to the input URL is loaded to the deck */
    deckGUI->fileFromPlaylist(matchingTrackURLs[rowNumber]); 
}

//// END OF CODE I WROTE MYSELF ////

/** When the table is updated, this funciton creates/updates 
custom components for delete buttons to be contained in cells. */
Component* PlaylistComponent::refreshComponentForCell(int rowNumber,
                                                    int columnId,
                                                    bool isRowSelected,
                                                    Component* existingComponentToUpdate)
{
    /** if the cell is in the second column */
    if (columnId == 2)
    {
        /** if there is no custom component in the cell */
        if (existingComponentToUpdate == nullptr)
        {
            //// START OF CODE I WROTE MYSELF ////

            /** creating a button to delete the cue in the given row */
            TextButton* btn = new TextButton{ "Delete" };
            /** setting the delete button colour to black */
            btn->setColour(TextButton::buttonColourId, Colours::black);
            /** assigning a lambda event listener to the button */
            btn->onClick = [this, rowNumber]()
                {
                    /** calling removeCuePosition to remove the given 
                     track name and URL from all vectors*/
                    removeTrack(rowNumber);

                    /** Updating the table to reflect the change */
                    tableComponent.updateContent();
                };

            //// END OF CODE I WROTE MYSELF ////

            /** storing the created button in the custom component */
            existingComponentToUpdate = btn;
        }
    }
    return existingComponentToUpdate;
}
/** Event listener for when a button is clicked
handles the button which adds tracks to the playlist */
void PlaylistComponent::buttonClicked(Button* button)
{
    /** Checking if the clicked button matches address of the add button */
    if (button == & addButton)
    {
        auto fileChooserFlags = FileBrowserComponent::canSelectFiles;
        chooser.launchAsync(fileChooserFlags, [this](const FileChooser& chooser)
            {
                //// START OF CODE I WROTE MYSELF ////

                /** Storing the file */
                File trackFile = chooser.getResult();
                /** Storing the file name */
                String fileNameString = trackFile.getFileName();
                /** Storing the file URL */
                URL trackURL = URL{ trackFile };
                 
                /** Passing input file name to function checkFileRepeat, 
                to check that the playlist does not contain a file with the same name */
                if (!checkFileRepeat(fileNameString))
                {
                    /** Passing the file name and URL as inputs to function addTrack,
                    * this adds the file name to vectors allTrackNames and matchingTrackNames,
                    * and adds the file URL to vectors allTrackURLs and matchingTrackURLs */
                    addTrack(fileNameString, trackURL);

                    /** Updating the table to show the added track */
                    tableComponent.updateContent();
                }

                //// END OF CODE I WROTE MYSELF ////
            });
    }
}

//// START OF CODE I WROTE MYSELF ////

/** Event listener function for when the search box text is changed
* Updates table component to show searched tracks */
void PlaylistComponent::textEditorTextChanged(juce::TextEditor& )
{
    /** The text in the editor */
    juce::String input = searchPlaylist.getText();

    /** Clearing matchingTrackNames and matchingTrackURLs,
    before updating them */
    matchingTrackNames.clear();
    matchingTrackURLs.clear();

    /** For loop iterates over all tracks */
    for (unsigned int i = 0 ; i < allTrackNames.size(); ++i)
    {
        /** If a playlist track name contains the input text */
        if (String(allTrackNames[i]).contains(input))
        {
            /** Colouring the text in the editor to show that a match is found */
            searchPlaylist.applyColourToAllText(Colours::red, true);

            /** pushing the matching playlist track name and URL to 
            matchingTrackNames and matchingTrackURLs respectively */
            matchingTrackNames.push_back(allTrackNames[i]);
            matchingTrackURLs.push_back(allTrackURLs[i]);
        }
    }
    /** Updating the table to display the updated matching tracks */
    tableComponent.updateContent();
}

/** This function takes an input file and saves playlist track names to it
* It takes another input file and saves playlist track URLs to it */
void PlaylistComponent::savePlaylist(const juce::File& file, const juce::File& URLFile) 
{
    /** Deleting the files before saving them */
    file.deleteFile();
    URLFile.deleteFile();

    /** Creating output streams for both files */
    FileOutputStream outputStream(file);
    FileOutputStream URLoutputStream(URLFile);

    /** If the output stream opened fine */
    if (outputStream.openedOk()) 
    {
        /** Traversing over all track names in allTrackNames */
        for (unsigned int i = 0; i < allTrackNames.size(); ++i)
        {
            /** Storing the track name to the output stream */
            outputStream.writeString(allTrackNames[i] + "\n");
        }
    }

    /** If the output stream opened fine */
    if (URLoutputStream.openedOk()) 
    {
        /** Traversing over all track URLs in allTrackNames */
        for (unsigned int i = 0; i < allTrackURLs.size(); ++i)
        {
            /** Storing the string representation of the track URL to the output stream */
            URLoutputStream.writeString(allTrackURLs[i].toString(true) + "\n");
        }
    }
}

/** This function takes an input file containing saved track names and loads playlist track names from it
* Additionally, it takes an input file containing saved track URLs and loads playlist URLs from it */
void PlaylistComponent::loadPlaylist(const juce::File& file, const juce::File& URLFile) 
{
    /** Passing input file to extractFileContentsToVector,
    extracts a string from each line of the file and pushes it to a vector 
    * Setting allTrackNames to the vector returned by extractFileContentsToVector */
    allTrackNames = extractFileContentsToVector(file);

    /** Creating a vector of strings that represent string representations of track URLs */
    std::vector<String> trackURLsAsStrings;

    /** Passing input URLfile to extractFileContentsToVector,
    extracts a string from each line of the file and pushes it to a vector
    * Setting trackURLsAsStrings to the vector returned by extractFileContentsToVector */
    trackURLsAsStrings = extractFileContentsToVector(URLfile);

    /** For loop traverses each string in trackURLsAsStrings,
    converts it to a URL and pushes it to allTrackURLs */
    for (unsigned int i = 0; i < trackURLsAsStrings.size(); ++i)
    {
        /** converting the string to URL */
        URL trackURL(trackURLsAsStrings[i]);

        /** pushing the URL to allTrackURLs if it is valid */
        if (trackURL.isWellFormed())
        {
            allTrackURLs.push_back(trackURL);
        }
    }
}

/** Removes a track from the playlist,
    by removing elements at the input index from vectors
    allTrackNames, allTrackURLs, matchingTrackNames, matchingTrackURLs */
void PlaylistComponent::removeTrack(int index)
{
    /** For loop iterates from the current index to the second last index */
    for (unsigned int i = index; i < allTrackNames.size() - 1; ++i)
    {
        /** In vectors allTrackNames, allTrackURLs, matchingTrackNames, matchingTrackURLs 
        the current element is assigned the value of the next element*/
        allTrackNames[i] = allTrackNames[i+1];
        allTrackURLs[i] = allTrackURLs[i + 1];
        matchingTrackNames[i] = matchingTrackNames[i+1]; 
        matchingTrackURLs[i] = matchingTrackURLs[i+1];
    }
    /** The last elements are removed from all vectors */
    allTrackNames.pop_back();
    allTrackURLs.pop_back();
    matchingTrackNames.pop_back();
    matchingTrackURLs.pop_back();
}

/** Takes input string file name
* Returns true if the playlist contains the track, false otherwise */
bool PlaylistComponent::checkFileRepeat(String trackName)
{
    /** For loop iterates over all track names */
    for (unsigned int i = 0; i < allTrackNames.size(); ++i)
    {
        /** Returns true if a track name in allTrackNames matches the input */
        if (allTrackNames[i] == trackName)
        {
            return true;
        }
    }
    /** Returns false if no track name in allTrackNames matches input */
    return false;
}

/** Adds a track to the playlist */
void PlaylistComponent::addTrack(String trackName, URL trackURL)
{
    /** Adds input track name to vectors allTrackNames and matchingTrackNames */
    allTrackNames.push_back(trackName);
    matchingTrackNames.push_back(trackName);

    /** Adds input track URL to vectors allTrackURLs and matchingTrackURLs */
    allTrackURLs.push_back(URL{ trackURL });
    matchingTrackURLs.push_back(URL{ trackURL });
}

/** Takes an input file, creates an input stream to read from the file
* Extracts a string from each line of the file and pushes it to a vector
* Returns the vector */
std::vector<String> PlaylistComponent::extractFileContentsToVector(File file)
{
    /** Creating a vector of strings*/
    std::vector<String> tracks;

    /** If the input file is a real file */
    if (file.existsAsFile()) 
    {
        /** Creating an input stream to read from the file */
        FileInputStream fileInputStream(file);

        /** If the stream opened fine */
        if (fileInputStream.openedOk()) 
        {
            /** Until the stream is not finished */
            while (!fileInputStream.isExhausted()) 
            {
                /** Storing a line from the stream */
                String line = fileInputStream.readNextLine().trim();
                
                /** Pushing the line to the vector, if it is not empty */
                if (line.isNotEmpty())
                {
                    tracks.push_back(line);
                }
            }
        }
        else 
        {
            DBG("Could not open file stream");
        }
    }
    else 
    {
        DBG("Not a file");
    }
    /** Returning the vector of strings extracted from the file */
    return tracks;
}

//// END OF CODE I WROTE MYSELF ////









    


