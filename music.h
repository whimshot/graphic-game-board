#include "drivers/audio.h"

// "Low Rider" by War (~140 BPM)
// Left channel: Main bass/sax riff (Octave 3 & 4)
// Right channel: Brass harmony (Octave 4 & 5)
const audio_note_t low_rider_notes[] = {
    // Bar 1: G - Bb - C - D - F - D - F (held)
    { PITCH_G3,  SILENCE,   NOTE_EIGHTH_140BPM  }, // G
    { PITCH_AS3, SILENCE,   NOTE_EIGHTH_140BPM  }, // Bb (A#)
    { PITCH_C4,  SILENCE,   NOTE_EIGHTH_140BPM  }, // C
    { PITCH_D4,  SILENCE,   NOTE_EIGHTH_140BPM  }, // D
    { PITCH_F4,  PITCH_F5,  NOTE_EIGHTH_140BPM  }, // F (brass harmony enters)
    { PITCH_D4,  PITCH_D5,  NOTE_EIGHTH_140BPM  }, // D
    { PITCH_F4,  PITCH_F5,  NOTE_QUARTER_140BPM }, // F (held quarter note)

    // Bar 2: G - (rest) - F - G (held) - (rest)
    { PITCH_G4,  PITCH_G5,  NOTE_EIGHTH_140BPM  }, // G (high peak)
    { SILENCE,   SILENCE,   NOTE_EIGHTH_140BPM  }, // Syncopated pause
    { PITCH_F4,  PITCH_F5,  NOTE_EIGHTH_140BPM  }, // F
    { PITCH_G4,  PITCH_G5,  NOTE_QUARTER_140BPM }, // G (held)
    { SILENCE,   SILENCE,   NOTE_EIGHTH_140BPM  }, // Turnaround rest

    // Repeat the 2-bar riff a second time
    { PITCH_G3,  SILENCE,   NOTE_EIGHTH_140BPM  },
    { PITCH_AS3, SILENCE,   NOTE_EIGHTH_140BPM  },
    { PITCH_C4,  SILENCE,   NOTE_EIGHTH_140BPM  },
    { PITCH_D4,  SILENCE,   NOTE_EIGHTH_140BPM  },
    { PITCH_F4,  PITCH_F5,  NOTE_EIGHTH_140BPM  },
    { PITCH_D4,  PITCH_D5,  NOTE_EIGHTH_140BPM  },
    { PITCH_F4,  PITCH_F5,  NOTE_QUARTER_140BPM },

    { PITCH_G4,  PITCH_G5,  NOTE_EIGHTH_140BPM  },
    { SILENCE,   SILENCE,   NOTE_EIGHTH_140BPM  },
    { PITCH_F4,  PITCH_F5,  NOTE_EIGHTH_140BPM  },
    { PITCH_G4,  PITCH_G5,  NOTE_QUARTER_140BPM },
    { SILENCE,   SILENCE,   NOTE_EIGHTH_140BPM  },

    // End-of-song sentinel for audio_play_song_blocking()
    { SILENCE,   SILENCE,   0 }
};

const audio_song_t low_rider_song = {
    .name = "lowrider",
    .notes = low_rider_notes,
    .description = "Low Rider - War"
};

// "Why Can't We Be Friends?" by War (~120 BPM, Key of C Major)
// Left channel: Bouncing reggae/funk bassline (Octave 3)
// Right channel: Main vocal & horn hook (Octave 4 & 5)
const audio_note_t why_cant_we_be_friends_notes[] = {
    // --- Phrase 1: "Why can't we be friends?" (Over C -> F) ---
    // "Why" (pickup beat)
    { PITCH_C3,  PITCH_G4,  NOTE_QUARTER_120BPM },
    // "can't"
    { PITCH_E3,  PITCH_A4,  NOTE_EIGHTH_120BPM  },
    // "we"
    { PITCH_G3,  PITCH_C5,  NOTE_EIGHTH_120BPM  },
    // "be"
    { PITCH_F3,  PITCH_A4,  NOTE_QUARTER_120BPM },
    // "friends?" (held)
    { PITCH_A3,  PITCH_G4,  NOTE_HALF_120BPM    },

    // --- Phrase 2: "Why can't we be friends?" (Over G -> C) ---
    // Rest / bass turnaround
    { PITCH_C3,  SILENCE,   NOTE_QUARTER_120BPM },
    // "Why"
    { PITCH_G3,  PITCH_G4,  NOTE_QUARTER_120BPM },
    // "can't"
    { PITCH_B3,  PITCH_A4,  NOTE_EIGHTH_120BPM  },
    // "we"
    { PITCH_D3,  PITCH_C5,  NOTE_EIGHTH_120BPM  },
    // "be"
    { PITCH_C3,  PITCH_D5,  NOTE_QUARTER_120BPM },
    // "friends?" (held)
    { PITCH_G3,  PITCH_C5,  NOTE_HALF_120BPM    },

    // --- Phrase 3: "Why can't we be friends?" (Repeat) ---
    { PITCH_E3,  SILENCE,   NOTE_QUARTER_120BPM },
    { PITCH_C3,  PITCH_G4,  NOTE_QUARTER_120BPM },
    { PITCH_E3,  PITCH_A4,  NOTE_EIGHTH_120BPM  },
    { PITCH_G3,  PITCH_C5,  NOTE_EIGHTH_120BPM  },
    { PITCH_F3,  PITCH_A4,  NOTE_QUARTER_120BPM },
    { PITCH_A3,  PITCH_G4,  NOTE_HALF_120BPM    },

    // --- Phrase 4: "Why can't we be friends?" (Final resolution) ---
    { PITCH_C3,  SILENCE,   NOTE_QUARTER_120BPM },
    { PITCH_G3,  PITCH_G4,  NOTE_QUARTER_120BPM },
    { PITCH_B3,  PITCH_A4,  NOTE_EIGHTH_120BPM  },
    { PITCH_D3,  PITCH_C5,  NOTE_EIGHTH_120BPM  },
    { PITCH_C3,  PITCH_D5,  NOTE_QUARTER_120BPM },
    { PITCH_C3,  PITCH_C5,  NOTE_HALF_120BPM    },

    // End-of-song sentinel for audio_play_song_blocking()
    { SILENCE,   SILENCE,   0 }
};

const audio_song_t why_cant_we_be_friends_song = {
    .name = "friends",
    .notes = why_cant_we_be_friends_notes,
    .description = "Why Can't We Be Friends - War"
};
