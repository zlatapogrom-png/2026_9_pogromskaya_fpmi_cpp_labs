#include <iostream>

#include "music_manager.h"
#include "track.h"

int main() {
    MusicManager manager(5, 3);

    Track track1 = {1, "Ecifircas", "Sewerslvt", 347};
    Track track2 = {2, "the black hole is too close!", "Rory in early 20s", 110};
    Track track3 = {3, "Xtal", "Aphex Twin", 293};
    Track track4 = {4, "Wonderwall", "Oasis", 259};
    Track track5 = {5, "CORSO", "Tyler, The Creator", 146};

    manager.addToPlaylist(track1);
    manager.addToPlaylist(track2);
    manager.addToPlaylist(track3);
    manager.addToPlaylist(track4);
    manager.addToPlaylist(track5);

    manager.playTrack(2);

    manager.skipForward(1);
    manager.skipBackward(1);

    manager.swapTracks(1, 3);

    manager.addToQueueFront(track4);
    manager.addToQueueBack(track5);

    manager.playNextTrack();

    manager.removeFromHistory(2);

    return 0;
}