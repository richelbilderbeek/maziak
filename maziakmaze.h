#ifndef MAZIAKMAZE_H
#define MAZIAKMAZE_H

#include <iosfwd>
#include <vector>

#include <random>
#include "maziakfwd.h"
#include "maziakmazesquare.h"
#include "maziakintmaze.h"

namespace ribi {
namespace maziak {

class Maze
{
  public:
  Maze(
    const int n_cols,
    const int n_rows,
    const int rng_seed
  );

  ///Make the enemies in sight move
  ///(all others are just standing still)
  ///Need RNG engine for movement of the enemies
  void MakeEnemiesMove(
    const int x,
    const int y,
    const int view_width,
    const int view_height,
    std::mt19937& rng_engine
    ) noexcept;

  ///Can I get a value at (x,y)?
  bool CanGet(const Coordinat c) const noexcept;

  ///Can I set a value at (x,y)? Same as CanGet
  bool CanSet(const Coordinat c) const noexcept { return CanGet(c); }

  ///Can a player move to coordinat (x,y) ?
  bool CanMoveTo(
    const Coordinat c,
    const bool has_sword,
    const bool show_solution
  ) const noexcept;

  MazeSquare Get(const Coordinat c) const;
  const auto& Get() const noexcept { return m_maze; }

  void Set(const Coordinat c, const MazeSquare s);

  private:

  ///Locations of walls, swords, prisoners, enemies
  std::vector<std::vector<MazeSquare>> m_maze;

  friend std::ostream& operator<<(std::ostream& os, const Maze& m) noexcept;
};

int Count(const MazeSquare i, const Maze& m);

///Create a maze with prisoners, swords, exit, begin and enemies
std::vector<std::vector<MazeSquare>> CreatePopulatedMaze(
  const IntMaze& int_maze,
  std::mt19937& rng_engine
);

///Create a maze with prisoners, swords, exit, begin and enemies
std::vector<std::vector<MazeSquare>> CreatePopulatedMaze(
  const IntMaze& int_maze,
  const int rng_seed
);

/// Minimal complete maze
/*
    0123456789012345678

 0  XXXXXXXXXXXXXXXXXXX
 1  X!        X       X
 2  XXXXXXXXX X XXXXX X
 3  X X   X X       X X
 4  X XXX X XXXXX X X X
 5  X X X         X+X+X
 6  X X XXXXX XXX XXXXX
 7  X          ZX    ZX
 8  XXXXXXXXX XXXXXXXXX
 9  X              +X+X
10  X X X X X XXXXXXX X
11  X+X X.X X      :X X
12  XXX XXXXXXX XXXXX X
13  X$  XZ            X
14  XXXXXXXXXXXXXXXXXXX

*/
Maze CreateTestMaze1() noexcept;

///Convert walls and roads, zeroes and ones to MazeSquares
std::vector<std::vector<MazeSquare>> ConvertMaze(
  const IntMaze& int_maze
) noexcept;

DistancesMaze CreateDistancesMaze(
  const Maze& m,
  const Coordinat& target
);

///Find a first maze square of the desired type
Coordinat FindFirst(const Maze& m, const MazeSquare s);

Coordinat FindExit(const Maze& m);
Coordinat FindStart(const Maze& m);

int get_n_cols(const Maze& m) noexcept;
int get_n_rows(const Maze& m) noexcept;

bool operator==(const Maze& lhs, const Maze& rhs) noexcept;

std::ostream& operator<<(std::ostream& os, const Maze& m) noexcept;
std::ostream& operator<<(std::ostream& os, const std::vector<std::vector<MazeSquare>>& m) noexcept;
std::ostream& operator<<(std::ostream& os, const std::vector<MazeSquare>& m) noexcept;

} //~namespace maziak
} //~namespace ribi

#endif // MAZIAKMAZE_H
