# OtoDecks - Audio Deck Mixer

> A dual-deck audio mixing application built in C++ using the JUCE framework, 
> featuring waveform display, cue management, persistent playlists, and 
> real-time audio mixing.

**Tech Stack:** C++ · JUCE Framework · OOP 

🎬 **[Video Demo](https://drive.google.com/file/d/1cdjIHFKE7FVOAAjDe7IyB3bLyp72fvY-/view?usp=sharing)** 

📄 **[View Project Report](docs/report.pdf)**

---

## Features

**Dual Deck Mixing** - two independent audio decks with a shared mixer source, 
colour coded green/purple to distinguish between decks

**Playback Controls** - play/pause toggle, rewind 3 seconds, forward 3 seconds, 
and a replay/loop toggle per deck

**Waveform Display** - real-time waveform rendering with a moving playhead 
and red cue markers at saved positions

**Cue System** - mark positions on a track and jump back to them instantly; 
cues are visualised as red rectangles on the waveform and cleared when a new 
track is loaded

**Volume and Speed Control** - rotary sliders per deck for gain and playback 
speed (resampling ratio)

**Position Slider** - horizontal slider that updates in sync with the audio 
player via a timer callback

**Playlist** - add tracks, delete tracks, and search tracks via a text editor; 
playlist persists between sessions by saving track names and URLs to text files 
on the desktop

---

## How to Run

Requires **JUCE**, **Projucer** and **Visual Studio 2022**.

1. Open the file `OtoDecks.jucer` in Projucer
2. Click the Visual Studio icon (top right) to generate the build files
3. Visual Studio opens automatically - press **Ctrl + F5** to build and run
