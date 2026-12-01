#ifndef GUARD_DAEMON_SONG_WORDS_H
#define GUARD_DAEMON_SONG_WORDS_H

// T-610: a summoned daemon's words appear in the field's text box as it sings them (src/daemon_song_words.c). DRAFT.
bool8 DaemonSongWords_Open(void);    // the box drawn, empty; FALSE when it could not be (nothing is shown)
void DaemonSongWords_Update(void);   // every frame while it sings
bool8 DaemonSongWords_Shown(void);   // any of its words were shown
void DaemonSongWords_Close(void);    // the box cleared and its inks given back

#endif // GUARD_DAEMON_SONG_WORDS_H
