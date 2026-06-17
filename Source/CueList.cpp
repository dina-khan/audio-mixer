#include "CueList.h"

//==============================================================================

//// START OF CODE I WROTE MYSELF ////
//// TAKING INSPIRATION FROM THE PLAYLIST CLASS ////

/** Constructor 
* Takes input pointer to an instance of DJAudioPlayer 
* Stores input in private variable
* Makes child components visible and adds a listener to the add button */
CueList::CueList(DJAudioPlayer* _player)
        //initializer list 
        //storing input pointer to instance of DJAudioPlayer
        :player(_player) 
{
    //adding the list of cues and button to add cues
    addAndMakeVisible(listCues);
    addAndMakeVisible(addCueButton);

    listCues.getHeader().addColumn("Cues", 1, 50);//this column will contain list of cues
    listCues.getHeader().addColumn(" ", 2, 20); //this column will contain buttons to delete cues
    listCues.setModel(this);

    addCueButton.addListener(this);//adding event listener to add cues when the button is clicked
}

/** Destructor */
CueList::~CueList()
{
}

/** drawing code for this component
takes input of graphic context */
void CueList::paint (juce::Graphics& g)
{
    //setting the table background colour to black
    listCues.setColour(TableListBox::backgroundColourId, Colours::black);
    //setting the button colour to blue
    addCueButton.setColour(TextButton::buttonColourId, Colours::blue);
    //setting the table header background colour to blue
    listCues.getHeader().setColour(TableHeaderComponent::backgroundColourId, Colours::blue);
    //setting the table header text colour to white
    listCues.getHeader().setColour(TableHeaderComponent::textColourId, Colours::white);
}

/** defines layout of child components when size changes */
void CueList::resized()
{
    double rowH = getHeight() / 5;
    listCues.setBounds(0, 0, getWidth(), 4 * rowH);
    addCueButton.setBounds(0, 4 * rowH, getWidth(), rowH);
}

/** gets amount of rows in table */
int CueList::getNumRows()
{
    /** setting the number of rows to the number of cues */
    return cuePositions.size();
}

/** paints table row backgrounds */
void CueList::paintRowBackground(Graphics& g,
    int rowNumber,
    int width,
    int height,
    bool rowIsSelected)
{   
    /** conditional statements set the row background colour
    to blue if selected, and red otherwise */
    if (rowIsSelected)
    {
        g.fillAll(Colours::blue);
    }
    else
    {
        g.fillAll(Colours::red);
    }
}

/** paints table cells */
void CueList::paintCell(Graphics& g,
    int rowNumber,
    int columnId,
    int width,
    int height,
    bool rowIsSelected)
{
    /** accessing the cue position for the current row and converting it to a strin */
    std::string cueString = std::to_string(cuePositions[rowNumber]);

    /** printing the string representation of the cue position on the cell */
    g.drawText(cueString, 2, 0, width, height, Justification::centredLeft, true);
}

/** when a cell is clicked, the audio player moves to cue corresponding to that cell */
void CueList::cellClicked(int rowNumber, int columnId, const MouseEvent&)
{
        //controlling pointer to DJAudioPlayer
        //setting its position to cue position in the given cell
        player->setPosition(cuePositions[rowNumber]);
}


/** When the table is updated, this funciton creates/updates 
custom components for delete buttons to be contained in cells. */ 
Component* CueList::refreshComponentForCell(int rowNumber,
    int columnId,
    bool isRowSelected,
    Component* existingComponentToUpdate)
{
    /** if the cell is in the second column */
    if (columnId == 2)
    {
        /**if there is no custom component in the cell*/
        if (existingComponentToUpdate == nullptr)
        {
            /** creating a button to delete the cue in the given row */
            TextButton* btn = new TextButton{ "-" };
            /** setting the delete button colour to black */
            btn->setColour(TextButton::buttonColourId, Colours::black);
            /** assigning a lambda event listener to the button */
            btn->onClick = [rowNumber, this]()
                {
                    /** calling removeCuePosition to remove the given
                    cue from vectors */
                    removeCuePosition(rowNumber);
                    /** updating the table to reflect the change */
                    listCues.updateContent();
                };
            /** storing the created button in the custom component */
            existingComponentToUpdate = btn;
        }
    }
    return existingComponentToUpdate;
}

/** event listener for when a button is clicked
handles the button which adds cues to the list */
void CueList::buttonClicked(Button* button)
{
    /** checking if the clicked button matches address of the add button */
    if (button == &addCueButton)
    {
        /** adds the current position and relative position of the audio player
        to the vector cuePositions and relativeCuePositions respectively */
        insertCuePosition();

        /** updating the table to reflect the inserted cue */
        listCues.updateContent();
    }
}

/** Removes elements at the input index from
vectors cuePositions and relativeCuePositions */
void CueList::removeCuePosition(int index)
{
    /** For loop iterates from the current index to the second last index */
    for (unsigned int i = index; i < cuePositions.size()-1; ++i)
    {
        /** In vectors cuePositions and relativeCuePositions,
        the current element is assigned the value of the next element */
        cuePositions[i] = cuePositions[i+1];
        relativeCuePositions[i] = relativeCuePositions[i+1];
    }
    /** the last elements are removed from both vectors */
    cuePositions.pop_back();
    relativeCuePositions.pop_back();
}

/** Cues the position of the audio player */
void CueList::insertCuePosition() 
{
    /** the current position of the audio player is added to the vector cuePositions */
    cuePositions.push_back(player->getPosition());
    /** the relative position of the audio player is added to the vector relativeCuePositions */
    relativeCuePositions.push_back(player->getPositionRelative());
}

/** this function clears vectors
relativeCuePositions and cuePositions
and updates the table */
void CueList::clearCues()
{
    /** clearing vector of cue positions */
    cuePositions.clear();
    /** clearing vector of relative cue positions */
    relativeCuePositions.clear();
    /** updating the table so it displays no cues */
    listCues.updateContent();
    listCues.repaint();
}

//// END OF CODE I WROTE MYSELF ////


