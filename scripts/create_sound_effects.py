#!/usr/bin/env python3
"""Create the sound effects of the game, as if played by an old sound chip.

These are the sounds of a fight. See GetFightSound in maziakgame.cpp
for which picture of the fight has which sound.

Usage, from the root folder of the repository:

    ./scripts/create_sound_effects.py

Creates WAV files in docs/sounds
"""

import random
from pathlib import Path

from create_music import SAMPLE_RATE, get_frequency, save


def create_silence(secs):
    """Create samples without sound."""
    return [0.0] * int(secs * SAMPLE_RATE)


def add_sweep(samples, begin, end, volume, start_secs=0.0, wobble=0.0):
    """Add a square wave that goes from one frequency (in Hz) to another."""
    start = int(start_secs * SAMPLE_RATE)
    n_samples = len(samples) - start
    phase = 0.0
    for i in range(n_samples):
        progress = i / n_samples
        frequency = begin * (end / begin) ** progress
        # Quickly go up and down, as in a growl
        if wobble and int(i / SAMPLE_RATE * 60.0) % 2:
            frequency *= 1.0 + wobble
        phase += frequency / SAMPLE_RATE
        loudness = volume * (1.0 - progress)
        samples[start + i] += loudness if phase % 1.0 < 0.5 else -loudness


def add_noise(samples, volume, hold, secs):
    """Add noise. The longer each value is held, the lower it sounds."""
    noise = random.Random(42)
    n_samples = min(len(samples), int(secs * SAMPLE_RATE))
    value = 0.0
    for i in range(n_samples):
        if i % hold == 0:
            value = noise.choice([-1.0, 1.0])
        samples[i] += volume * value * (1.0 - i / n_samples)


def add_melody(samples, notes, volume):
    """Add notes, which are pairs of a name and a length in seconds."""
    position = 0
    for note, secs in notes:
        n_samples = int(secs * SAMPLE_RATE)
        frequency = get_frequency(note)
        for i in range(min(n_samples, len(samples) - position)):
            loudness = volume * (1.0 - 0.7 * i / n_samples)
            is_high = (i * frequency / SAMPLE_RATE) % 1.0 < 0.5
            samples[position + i] += loudness if is_high else -loudness
        position += n_samples


def create_sword():
    """A sword hits the enemy: a metallic clang."""
    samples = create_silence(0.2)
    add_noise(samples, 0.35, 1, 0.05)
    # Frequencies that are not in harmony sound like metal
    add_sweep(samples, 1480.0, 1400.0, 0.22)
    add_sweep(samples, 2217.0, 2100.0, 0.18)
    return samples


def create_punch():
    """A player without a sword hits the enemy: a dull thud."""
    samples = create_silence(0.15)
    add_noise(samples, 0.35, 24, 0.08)
    add_sweep(samples, 190.0, 60.0, 0.45)
    return samples


def create_growl():
    """The enemy attacks."""
    samples = create_silence(0.3)
    add_noise(samples, 0.15, 12, 0.3)
    add_sweep(samples, 130.0, 70.0, 0.45, wobble=0.5)
    return samples


def create_won():
    """The player cheers on top of the enemy: a short fanfare."""
    samples = create_silence(0.62)
    add_melody(samples, [("A4", 0.08), ("C5", 0.08), ("E5", 0.08), ("A5", 0.38)], 0.4)
    return samples


def create_lost():
    """The enemy has won: tones that go down, then a low rumble."""
    samples = create_silence(0.95)
    add_melody(samples, [("E4", 0.15), ("D#4", 0.15), ("D4", 0.15)], 0.4)
    add_sweep(samples, 262.0, 45.0, 0.45, start_secs=0.45, wobble=0.1)
    return samples


def main():
    """Create all sound effects."""
    folder = Path("docs/sounds")
    folder.mkdir(parents=True, exist_ok=True)
    save(create_sword(), folder / "fight_sword.wav")
    save(create_punch(), folder / "fight_punch.wav")
    save(create_growl(), folder / "fight_growl.wav")
    save(create_won(), folder / "fight_won.wav")
    save(create_lost(), folder / "fight_lost.wav")


if __name__ == "__main__":
    main()
