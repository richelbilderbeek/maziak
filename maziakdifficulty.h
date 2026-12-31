#ifndef MAZIAKDIFFICULTY_H
#define MAZIAKDIFFICULTY_H

#include <string>

namespace ribi {
namespace maziak {

enum class Difficulty { easy, medium, hard };

///The name of the music track in the maze, such as 'maze_easy'
std::string GetMazeTrack(const Difficulty difficulty);

} //~namespace maziak
} //~namespace ribi

#endif // MAZIAKDIFFICULTY_H
