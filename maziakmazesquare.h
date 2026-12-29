#ifndef MAZIAKMAZESQUARE_H
#define MAZIAKMAZESQUARE_H

#include <cassert>
#include <array>
#include <iosfwd>
#include <string>

namespace ribi {
namespace maziak {

enum class MazeSquare
{
  empty,
  wall,
  enemy,
  prisoner,
  sword,
  exit,
  start, //Initial starting position
  treasure
};

constexpr std::array<MazeSquare, 8> get_all_maze_squares()
{
  return
  {
    MazeSquare::empty,
    MazeSquare::wall,
    MazeSquare::enemy,
    MazeSquare::prisoner,
    MazeSquare::sword,
    MazeSquare::exit,
    MazeSquare::start,
    MazeSquare::treasure
  };
}

///ASCII art
constexpr char to_char(const MazeSquare s) noexcept
{
  switch (s)
  {
    case MazeSquare::empty: return ' ';
    case MazeSquare::wall: return 'X';
    case MazeSquare::enemy: return 'Z';
    case MazeSquare::prisoner: return ':';
    case MazeSquare::sword: return '+';
    case MazeSquare::exit: return '!';
    case MazeSquare::treasure: return '$';
    default: break;
  }
  assert(s == MazeSquare::start);
  return '.';
}

std::string to_str(const MazeSquare s) noexcept;

std::ostream& operator<<(std::ostream& os, const MazeSquare s) noexcept;


} //~namespace maziak
} //~namespace ribi

#endif // MAZIAKMAZESQUARE_H
