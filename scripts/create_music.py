#!/usr/bin/env python3
"""Create the music of the game, as if played by an old sound chip.

The sound chip has three square wave channels (melody, chords and bass)
and one noise channel (drums), similar to those of an MSX or ZX Spectrum.
The music is composed for this game: it is not based on other music.

Usage, from the root folder of the repository:

    ./scripts/create_music.py

Creates WAV files in docs/music
"""

import random
import wave
from pathlib import Path

SAMPLE_RATE = 22050
EIGHTHS_PER_BAR = 8
SEMITONES = {"C": 0, "D": 2, "E": 4, "F": 5, "G": 7, "A": 9, "B": 11}

CHORDS = {
    "Am": ["A3", "C4", "E4"],
    "C": ["C4", "E4", "G4"],
    "Dm": ["D4", "F4", "A4"],
    "E": ["E4", "G#4", "B4"],
    "F": ["F3", "A3", "C4"],
    "G": ["G3", "B3", "D4"],
}

# In the melodies, 'A4:3' is an A in octave 4 that lasts 3 eighth notes,
# 'R' is a rest and '|' separates the bars

# A cheerful march, to start an adventure
MENU = {
    "beats_per_minute": 132,
    "chords": "Am F C G Am F G E Dm Am Dm E Am F E Am".split(),
    "melody": """
        A4:3 C5:1 E5:2 C5:2 | F5:3 E5:1 C5:2 A4:2 |
        G4:3 C5:1 E5:2 G5:2 | D5:3 B4:1 D5:4 |
        A4:3 C5:1 E5:2 A5:2 | G5:1 F5:1 E5:2 F5:2 C5:2 |
        D5:2 B4:2 G4:2 B4:2 | E5:2 G#4:2 B4:4 |
        F5:3 D5:1 A4:2 D5:2 | E5:3 C5:1 A4:4 |
        F5:1 E5:1 D5:2 F5:2 A5:2 | G#5:3 E5:1 B4:4 |
        A5:2 E5:2 C5:2 E5:2 | F5:2 C5:2 A4:2 C5:2 |
        B4:1 C5:1 D5:2 G#4:2 B4:2 | A4:6 R:2
    """,
    "bass": [0, 0, 7, 0, 0, 0, 7, 12],
    "kicks": [0, 4],
    "snares": [2, 6],
}

# An easy maze. Sneaking around in a maze with enemies: a slow melody over a restless bass
MAZE_EASY = {
    "beats_per_minute": 112,
    "chords": "Am Am F E Am Am Dm E F G Am Am Dm Am E E".split(),
    "melody": """
        E5:6 D5:2 | C5:4 B4:4 | A4:6 C5:2 | B4:8 |
        E5:6 F5:2 | E5:4 C5:4 | D5:6 F5:2 | E5:4 G#4:4 |
        C5:6 A4:2 | D5:6 B4:2 | C5:4 E5:4 | A4:8 |
        F5:4 D5:4 | E5:4 C5:4 | B4:4 G#4:4 | E4:4 B4:4
    """,
    "bass": [0, 0, 12, 0, 7, 0, 12, 7],
    "kicks": [0, 3],
    "snares": [6],
}

# A medium maze: a bigger adventure, with a faster melody that keeps on searching
MAZE_MEDIUM = {
    "beats_per_minute": 128,
    "chords": "Dm F C Am Dm F E E Am C G Dm F Dm E Am".split(),
    "melody": """
        D5:2 A4:1 D5:1 F5:2 E5:2 | F5:2 C5:1 F5:1 A5:2 G5:2 |
        G5:3 E5:1 C5:4 | E5:2 C5:2 A4:4 |
        D5:2 A4:1 D5:1 F5:2 A5:2 | A5:3 G5:1 F5:2 C5:2 |
        E5:2 D5:2 B4:2 G#4:2 | B4:8 |
        C5:2 A4:1 C5:1 E5:2 A5:2 | G5:3 E5:1 C5:2 E5:2 |
        D5:2 B4:1 D5:1 G5:2 F5:2 | F5:2 E5:2 D5:4 |
        A5:2 F5:1 A5:1 C5:2 F5:2 | F5:2 D5:2 A4:2 D5:2 |
        E5:2 B4:2 G#4:2 B4:2 | A4:8
    """,
    "bass": [0, 0, 7, 0, 12, 0, 7, 0],
    "kicks": [0, 3, 4],
    "snares": [2, 6],
}

# A hard maze: enemies everywhere, with a hurried melody over a pounding bass
MAZE_HARD = {
    "beats_per_minute": 164,
    "chords": "Am Am F E Am Dm E E F G Am F Dm E Am E".split(),
    "melody": """
        A5:1 E5:1 C5:1 E5:1 A5:2 G#5:2 | A5:1 E5:1 C5:1 E5:1 B5:2 C6:2 |
        C6:2 A5:2 F5:2 A5:2 | B5:2 G#5:2 E5:4 |
        A5:1 G5:1 E5:1 C5:1 A4:4 | D5:1 F5:1 A5:2 F5:2 D5:2 |
        E5:1 G#5:1 B5:2 G#5:2 E5:2 | B5:1 A5:1 G#5:2 E5:4 |
        F5:2 C5:1 F5:1 A5:2 C6:2 | B5:2 G5:1 B5:1 D6:2 B5:2 |
        C6:3 B5:1 A5:2 E5:2 | A5:2 F5:2 C5:4 |
        D5:1 E5:1 F5:1 E5:1 D5:2 A5:2 | G#5:2 B5:2 E5:4 |
        A5:1 E5:1 A4:2 C5:2 E5:2 | G#4:2 B4:2 E5:4
    """,
    "bass": [0, 0, 0, 12, 0, 0, 0, 7],
    "kicks": [0, 3, 4],
    "snares": [2, 6, 7],
}

# The player has won: the march of the menu again, now faster and in a major key
GAME_WON = {
    "beats_per_minute": 152,
    "chords": "C F G C Am F G C".split(),
    "melody": """
        C5:3 E5:1 G5:2 E5:2 | A5:3 G5:1 F5:2 A5:2 |
        G5:3 F5:1 D5:2 B4:2 | C5:2 E5:2 G5:4 |
        A5:3 G5:1 E5:2 C5:2 | F5:2 G5:1 A5:1 F5:2 A5:2 |
        B5:3 A5:1 G5:2 B5:2 | C6:6 R:2
    """,
    "bass": [0, 0, 7, 0, 0, 0, 7, 12],
    "kicks": [0, 4],
    "snares": [2, 6, 7],
}

# The player has died: the melody of the easy maze again,
# now slow, sinking lower and without drums
GAME_OVER = {
    # First, let the sound of the lost fight fade away
    "silent_secs": 0.8,
    "beats_per_minute": 76,
    "chords": "Am Dm E Am F Dm E Am".split(),
    "melody": """
        E5:6 D5:2 | F5:4 D5:4 | E5:2 D5:2 B4:2 G#4:2 | A4:8 |
        C5:6 A4:2 | A4:4 F4:4 | E4:4 G#4:4 | A4:6 R:2
    """,
    "bass": [0, None, None, None, 0, None, None, None],
    "kicks": [],
    "snares": [],
}


def get_frequency(note, semitones=0):
    """Get the frequency of a note, such as 'G#4', in Hz."""
    octave = int(note[-1])
    pitch = SEMITONES[note[0]] + (1 if "#" in note else 0)
    # A4 is 440 Hz
    distance = (octave - 4) * 12 + pitch - 9 + semitones
    return 440.0 * 2.0 ** (distance / 12.0)


def add_square_wave(samples, start, length, frequency, volume, duty):
    """Add a note, that gets softer in steps, as old sound chips do."""
    n_samples = int(length * 0.92)  # A short silence separates the notes
    period = SAMPLE_RATE / frequency
    for i in range(n_samples):
        if start + i >= len(samples):
            return
        step = int(8.0 * i / n_samples)
        loudness = volume * (1.0 - 0.08 * step)
        is_high = (i / period) % 1.0 < duty
        samples[start + i] += loudness if is_high else -loudness


def add_noise(samples, start, secs, volume, hold, noise):
    """Add a drum. The longer the noise is held, the lower it sounds."""
    n_samples = int(secs * SAMPLE_RATE)
    value = 0.0
    for i in range(n_samples):
        if start + i >= len(samples):
            return
        if i % hold == 0:
            value = noise.choice([-1.0, 1.0])
        samples[start + i] += volume * value * (1.0 - i / n_samples)


def create_samples(song):
    """Create the samples of a song, which are between -1 and 1."""
    eighth = 60.0 / song["beats_per_minute"] / 2.0 * SAMPLE_RATE
    chords = song["chords"]
    bars = [bar.split() for bar in song["melody"].split("|")]
    assert len(bars) == len(chords)
    samples = [0.0] * int(len(chords) * EIGHTHS_PER_BAR * eighth)
    noise = random.Random(42)

    for bar_index, (chord, bar) in enumerate(zip(chords, bars)):
        first = bar_index * EIGHTHS_PER_BAR
        # Melody
        position = first
        for token in bar:
            note, n_eighths = token.split(":")
            if note != "R":
                add_square_wave(
                    samples, int(position * eighth), int(n_eighths) * eighth,
                    get_frequency(note), 0.24, 0.5,
                )
            position += int(n_eighths)
        assert position == first + EIGHTHS_PER_BAR, f"Bar {bar_index + 1}"
        # Chords, as fast broken chords
        for i in range(2 * EIGHTHS_PER_BAR):
            add_square_wave(
                samples, int((first + i / 2.0) * eighth), eighth / 2.0,
                get_frequency(CHORDS[chord][i % 3]), 0.09, 0.25,
            )
        # Bass, two octaves below the chord
        for i, semitones in enumerate(song["bass"]):
            if semitones is None:
                continue
            add_square_wave(
                samples, int((first + i) * eighth), eighth,
                get_frequency(CHORDS[chord][0], semitones - 24), 0.2, 0.5,
            )
        # Drums
        for i in song["kicks"]:
            add_noise(samples, int((first + i) * eighth), 0.07, 0.25, 40, noise)
        for i in song["snares"]:
            add_noise(samples, int((first + i) * eighth), 0.09, 0.14, 3, noise)
    return [0.0] * int(song.get("silent_secs", 0.0) * SAMPLE_RATE) + samples


def save(samples, filename):
    """Save as an 8-bit mono WAV file."""
    with wave.open(str(filename), "wb") as file:
        file.setnchannels(1)
        file.setsampwidth(1)
        file.setframerate(SAMPLE_RATE)
        file.writeframes(
            bytes(max(0, min(255, round(128 + 127 * s))) for s in samples)
        )


def main():
    """Create all music."""
    folder = Path("docs/music")
    folder.mkdir(parents=True, exist_ok=True)
    save(create_samples(MENU), folder / "menu.wav")
    save(create_samples(MAZE_EASY), folder / "maze_easy.wav")
    save(create_samples(MAZE_MEDIUM), folder / "maze_medium.wav")
    save(create_samples(MAZE_HARD), folder / "maze_hard.wav")
    save(create_samples(GAME_WON), folder / "game_won.wav")
    save(create_samples(GAME_OVER), folder / "game_over.wav")


if __name__ == "__main__":
    main()
