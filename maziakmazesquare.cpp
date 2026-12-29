#include "maziakmazesquare.h"

#include <cassert>
#include <iostream>

std::string ribi::maziak::to_str(const MazeSquare s) noexcept
{
  switch (s)
  {
    case MazeSquare::empty: return "empty";
    case MazeSquare::wall: return "wall";
    case MazeSquare::enemy: return "enemy";
    case MazeSquare::prisoner: return "prisoner";
    case MazeSquare::sword: return "sword";
    case MazeSquare::exit: return "exit";
    case MazeSquare::treasure: return "treasure";
    default: break;
  }
  assert(s == MazeSquare::start);
  return "start";
}

std::ostream& ribi::maziak::operator<<(std::ostream& os, const MazeSquare s) noexcept
{
  os << to_char(s);
  return os;
}
