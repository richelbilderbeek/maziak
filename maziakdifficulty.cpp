#include "maziakdifficulty.h"

std::string ribi::maziak::GetMazeTrack(const Difficulty difficulty)
{
  switch (difficulty)
  {
    case Difficulty::easy: return "maze_easy";
    case Difficulty::medium: return "maze_medium";
    case Difficulty::hard: break;
  }
  return "maze_hard";
}
