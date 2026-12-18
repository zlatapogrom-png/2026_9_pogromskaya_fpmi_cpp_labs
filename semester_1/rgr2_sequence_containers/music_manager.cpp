#include "music_manager.h"

#include <iostream>
#include <algorithm>
#include <fstream>

MusicManager::MusicManager(std::size_t maxHistorySize, std::size_t saveInterval) {
    this->maxHistorySize = maxHistorySize;
    this->saveInterval = saveInterval;

    if (this->saveInterval == 0) {
        this->saveInterval = 1;
    }
}


void MusicManager::addToPlaylist(const Track& track) {
    for (const Track& existing : playlist) {
        if (existing.id == track.id) {
            std::cout << "Track with this ID already exists!\n";
            return;
        }
    }

    playlist.push_back(track);
}

void MusicManager::playTrack(std::size_t trackNumber) {
    if (trackNumber == 0 || trackNumber > playlist.size()) {
        std::cout << "invalid track number!\n";
        return;
    }

    currentTrackIndex = trackNumber - 1;

    const Track& track = playlist[currentTrackIndex];

    std::cout << "now playing: " << track.title << '\n';
    std::cout << "artist: " << track.singers << '\n';

    addToHistory(track);
}

void MusicManager::skipForward(std::size_t count) {
    if (playlist.empty()) {
        std::cout << "playlist is empty!\n";
        return;
    }

    if (currentTrackIndex == -1) {
        std::cout << "no track is currently playing!\n";
        return;
    }

    if (currentTrackIndex + count >= playlist.size()) {
        std::cout << "cannot skip forward!\n";
        return;
    }

    currentTrackIndex += count;

    const Track& track = playlist[currentTrackIndex];

    std::cout << "now playing: " << track.title << '\n';

    addToHistory(track);
}

void MusicManager::skipBackward(std::size_t count) {
    if (playlist.empty()) {
        std::cout << "playlist is empty!\n";
        return;
    }

    if (currentTrackIndex == -1) {
        std::cout << "no track is currently playing!\n";
        return;
    }

    if (count > static_cast<std::size_t>(currentTrackIndex)) {
        std::cout << "cannot skip backward!\n";
        return;
    }

    currentTrackIndex -= count;

    const Track& track = playlist[currentTrackIndex];

    std::cout << "now playing: " << track.title << '\n';

    addToHistory(track);
}

void MusicManager::swapTracks(std::size_t first, std::size_t second) {
    if (first == 0 || second == 0 || first > playlist.size() || second > playlist.size()) {
        std::cout << "invalid track number!\n";
        return;
    }

    std::swap(playlist[first - 1], playlist[second - 1]);

    if (currentTrackIndex == static_cast<int>(first - 1)) {
        currentTrackIndex = static_cast<int>(second - 1);
    } else if (currentTrackIndex == static_cast<int>(second - 1)) {
        currentTrackIndex = static_cast<int>(first - 1);
    }

    std::cout << "tracks swapped!\n";
}



void MusicManager::addToQueueFront(const Track& track) {
    playNext.push_front(track);
}


void MusicManager::addToQueueBack(const Track& track) {
    playNext.push_back(track);
}


void MusicManager::playNextTrack() {
    if (playNext.empty()) {
        std::cout << "queue is empty!\n";
        return;
    }

    const Track& track = playNext.front();

    std::cout << "now playing: " << track.title << '\n';
    std::cout << "artist: " << track.singers << '\n';

    addToHistory(track);

    playNext.pop_front();
}



void MusicManager::addToHistory(const Track& track) {
    history.push_front(track);

    if (history.size() > maxHistorySize) {
        history.pop_back();
    }

    addedSinceSave++;

    if (addedSinceSave >= saveInterval) {
        saveHistoryToFile();
        addedSinceSave = 0;
    }
}


void MusicManager::saveHistoryToFile() const {
    std::ofstream file("history.txt");

    if (!file.is_open()) {
        std::cout << "cannot open history.txt!\n";
        return;
    }

    for (const Track& track : history) {
        file << track.id << '\n';
        file << track.title << '\n';
        file << track.singers << '\n';
        file << track.duration << '\n';
        file << '\n';
    }

    file.close();
}


void MusicManager::removeFromHistory(int id) {
    bool removed = false;

    for (std::list<Track>::iterator it = history.begin(); it != history.end(); ++it) {

        if (it->id == id) {
            history.erase(it);
            removed = true;
            break;
        }
    }

    if (removed) {
        saveHistoryToFile();
        std::cout << "track removed from history!\n";
    } else {
        std::cout << "track not found!\n";
    }

    saveHistoryToFile();
}
