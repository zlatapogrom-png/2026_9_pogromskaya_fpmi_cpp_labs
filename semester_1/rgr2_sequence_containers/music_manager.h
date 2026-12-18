#pragma once

#include <vector>
#include <deque>
#include <list>
#include <cstddef>

#include "track.h"

class MusicManager {
private:
    std::vector<Track> playlist;
    std::deque<Track> playNext;
    std::list<Track> history;

    int currentTrackIndex = -1;

    std::size_t maxHistorySize;
    std::size_t saveInterval;
    std::size_t addedSinceSave = 0;

public:
    MusicManager(std::size_t maxHistorySize, std::size_t saveInterval);

    void addToPlaylist(const Track& track);
    void playTrack(std::size_t trackNumber);
    void skipForward(std::size_t count);
    void skipBackward(std::size_t count);
    void swapTracks(std::size_t first, std::size_t second);

    void addToQueueFront(const Track& track);
    void addToQueueBack(const Track& track);
    void playNextTrack();

    void addToHistory(const Track& track);
    void removeFromHistory(int id);
    void saveHistoryToFile() const;
};