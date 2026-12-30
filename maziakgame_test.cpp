#include "maziakgame.h"

#include <iostream>
#include <boost/test/unit_test.hpp>

#include "maziaksprite.h"

using namespace ribi::maziak;

BOOST_AUTO_TEST_CASE(maziak_CreateTestGame1)
{
  const Game g{CreateTestGame1()};
  BOOST_CHECK(!g.GetDoShowSolution());
}

BOOST_AUTO_TEST_CASE(maziak_Game_construction)
{
  const auto n_cols = 15;
  const auto n_rows = 11;
  const int rng_seed{145};
  const Game g{Maze{n_cols, n_rows, rng_seed}};
  BOOST_CHECK_EQUAL(n_cols, get_n_cols(g));
  BOOST_CHECK_EQUAL(n_rows, get_n_rows(g));
}

BOOST_AUTO_TEST_CASE(maziak_game_stream_out)
{
  const Game g{CreateTestMaze1()};
  std::stringstream s;
  s << g;
  const auto t = to_str(g);
  BOOST_CHECK(!s.str().empty());
  BOOST_CHECK_EQUAL(s.str(), t);
}

BOOST_AUTO_TEST_CASE(maziak_CreateTestMainDialog1)
{
  const auto g = CreateTestGame1();
  const auto m1 = g.GetMaze().Get();
  const auto m2 = CreateTestMaze1().Get();
  BOOST_CHECK_EQUAL(m1, m2);
}


BOOST_AUTO_TEST_CASE(maziak_game_can_get_sprites_no_path)
{
  const Game g{CreateTestGame1()};

  //Wall in maze
  {
    const auto c = FindFirst(g, MazeSquare::wall);
    const auto measured = g.GetSprites(c);
    const auto expected = { Sprite::wall };
    BOOST_CHECK_EQUAL_COLLECTIONS(
      std::begin(expected), std::end(expected),
      std::begin(measured), std::end(measured)
    );
  }
  //Wall out of maze
  {
    const auto c = Coordinat(-2,-2);
    const auto measured = g.GetSprites(c);
    const auto expected = { Sprite::wall };
    BOOST_CHECK_EQUAL_COLLECTIONS(
      std::begin(expected), std::end(expected),
      std::begin(measured), std::end(measured)
    );
  }
  //Road
  {
    const auto c = FindFirst(g, MazeSquare::empty);
    const auto measured = g.GetSprites(c);
    const auto expected = { Sprite::empty };
    BOOST_CHECK_EQUAL_COLLECTIONS(
      std::begin(expected), std::end(expected),
      std::begin(measured), std::end(measured)
    );
  }
  //Sword
  {
    const auto c = FindFirst(g, MazeSquare::sword);
    const auto measured = g.GetSprites(c);
    const auto expected = { Sprite::sword };
    BOOST_CHECK_EQUAL_COLLECTIONS(
      std::begin(expected), std::end(expected),
      std::begin(measured), std::end(measured)
    );
  }
  //Start should not be visible, but player on it is
  {
    const auto c = FindFirst(g, MazeSquare::start);
    assert(g.GetMaze().Get(c) == MazeSquare::start);
    const auto measured = g.GetSprites(c);
    const auto expected = { Sprite::player_look_down_sword };
    BOOST_CHECK_EQUAL_COLLECTIONS(
      std::begin(expected), std::end(expected),
      std::begin(measured), std::end(measured)
    );
  }
  //Exit
  {
    const auto c = FindFirst(g, MazeSquare::exit);
    assert(g.GetMaze().Get(c) == MazeSquare::exit);
    const auto measured = g.GetSprites(c);
    const auto expected = { Sprite::exit };
    BOOST_CHECK_EQUAL_COLLECTIONS(
      std::begin(expected), std::end(expected),
      std::begin(measured), std::end(measured)
    );
  }
  //Prisoner 1
  {
    const auto c = FindFirst(g, MazeSquare::prisoner);
    const int enemy_frame{0};
    const int prisoner_frame{0};
    const auto measured = g.GetSprites(c, enemy_frame, prisoner_frame);
    const auto expected = { Sprite::prisoner1 };
    BOOST_CHECK_EQUAL_COLLECTIONS(
      std::begin(expected), std::end(expected),
      std::begin(measured), std::end(measured)
    );
  }
  //Prisoner 2
  {
    const auto c = FindFirst(g, MazeSquare::prisoner);
    const int enemy_frame{0};
    const int prisoner_frame{1};
    const auto measured = g.GetSprites(c, enemy_frame, prisoner_frame);
    const auto expected = { Sprite::prisoner2 };
    BOOST_CHECK_EQUAL_COLLECTIONS(
      std::begin(expected), std::end(expected),
      std::begin(measured), std::end(measured)
    );
  }
  //Enemy 1
  {
    const auto c = FindFirst(g, MazeSquare::enemy);
    const int enemy_frame{0};
    const int prisoner_frame{0};
    const auto measured = g.GetSprites(c, enemy_frame, prisoner_frame);
    const auto expected = { Sprite::enemy1 };
    BOOST_CHECK_EQUAL_COLLECTIONS(
      std::begin(expected), std::end(expected),
      std::begin(measured), std::end(measured)
    );
  }
  //Enemy 2
  {
    const auto c = FindFirst(g, MazeSquare::enemy);
    const int enemy_frame{1};
    const int prisoner_frame{0};
    const auto measured = g.GetSprites(c, enemy_frame, prisoner_frame);
    const auto expected = { Sprite::enemy2 };
    BOOST_CHECK_EQUAL_COLLECTIONS(
      std::begin(expected), std::end(expected),
      std::begin(measured), std::end(measured)
    );
  }


  //std::copy(std::begin(measured), std::end(measured),
  // std::ostream_iterator<Sprite>(std::cerr, ", "));
}

BOOST_AUTO_TEST_CASE(maziak_game_can_get_sprites_path_visible)
{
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
  Game g{CreateTestGame1()};
  g.SetDoShowSolution(true);
  //std::cerr << '\n' << g << '\n';
  //Wall in maze
  {
    const auto c = FindFirst(g, MazeSquare::wall);
    const auto measured = g.GetSprites(c);
    const auto expected = { Sprite::wall };
    BOOST_CHECK_EQUAL_COLLECTIONS(
      std::begin(expected), std::end(expected),
      std::begin(measured), std::end(measured)
    );
  }
  //Wall out of maze
  {
    const auto measured = g.GetSprites(Coordinat(-2, -2));
    const auto expected = { Sprite::wall };
    BOOST_CHECK_EQUAL_COLLECTIONS(
      std::begin(expected), std::end(expected),
      std::begin(measured), std::end(measured)
    );
  }
  //Road, not solution
  {
    Coordinat c{1, 1};
    while (g.GetMaze().Get(c) != MazeSquare::empty || g.GetSolution().Get(c) == 1)
    {
      c = c.first + 1 < get_n_cols(g) ? get_right(c) : Coordinat(1, c.second + 1);
    }
    const auto measured = g.GetSprites(c);
    const auto expected = { Sprite::empty };
    BOOST_CHECK_EQUAL_COLLECTIONS(
      std::begin(expected), std::end(expected),
      std::begin(measured), std::end(measured)
    );
  }
  #ifdef DO_TEST_THIS_20170408
  //This is a harder test to setup, payoff expected to be low
  //Road, solution
  {
    const auto c = FindFirst(g, MazeSquare::exit);
    const auto measured = g.GetSprites(c);
    const auto expected = { Sprite::path };
    BOOST_CHECK_EQUAL_COLLECTIONS(
      std::begin(expected), std::end(expected),
      std::begin(measured), std::end(measured)
    );
  }
  #endif
  //Sword
  {
    const auto c = FindFirst(g, MazeSquare::sword);
    const auto measured = g.GetSprites(c);
    const auto expected = { Sprite::sword };
    BOOST_CHECK_EQUAL_COLLECTIONS(
      std::begin(expected), std::end(expected),
      std::begin(measured), std::end(measured)
    );
  }
  //Start should not be visible, but solution should be shown, would not
  //the player stand on it
  {
    const auto c = FindFirst(g, MazeSquare::start);
    assert(g.GetMaze().Get(c) == MazeSquare::start);
    const auto measured = g.GetSprites(c);
    const auto expected = { Sprite::player_look_down_sword };
    BOOST_CHECK_EQUAL_COLLECTIONS(
      std::begin(expected), std::end(expected),
      std::begin(measured), std::end(measured)
    );
  }
  //Exit
  {
    const auto c = FindFirst(g, MazeSquare::exit);
    assert(g.GetMaze().Get(c) == MazeSquare::exit);
    const auto measured = g.GetSprites(c);
    const auto expected = { Sprite::exit };
    BOOST_CHECK_EQUAL_COLLECTIONS(
      std::begin(expected), std::end(expected),
      std::begin(measured), std::end(measured)
    );
  }
  //Prisoner 1
  {
    const auto c = FindFirst(g, MazeSquare::prisoner);
    const int enemy_frame{0};
    const int prisoner_frame{0};
    const auto measured = g.GetSprites(c, enemy_frame, prisoner_frame);
    const auto expected = { Sprite::prisoner1 };
    BOOST_CHECK_EQUAL_COLLECTIONS(
      std::begin(expected), std::end(expected),
      std::begin(measured), std::end(measured)
    );
  }
  //Prisoner 2
  {
    const auto c = FindFirst(g, MazeSquare::prisoner);
    const int enemy_frame{0};
    const int prisoner_frame{1};
    const auto measured = g.GetSprites(c, enemy_frame, prisoner_frame);
    const auto expected = { Sprite::prisoner2 };
    BOOST_CHECK_EQUAL_COLLECTIONS(
      std::begin(expected), std::end(expected),
      std::begin(measured), std::end(measured)
    );
  }
  //Enemy 1
  {
    const auto c = FindFirst(g, MazeSquare::enemy);
    const int enemy_frame{0};
    const int prisoner_frame{0};
    const auto measured = g.GetSprites(c, enemy_frame, prisoner_frame);
    const auto expected = { Sprite::enemy1 };
    BOOST_CHECK_EQUAL_COLLECTIONS(
      std::begin(expected), std::end(expected),
      std::begin(measured), std::end(measured)
    );
  }
  //Enemy 2
  {
    const auto c = FindFirst(g, MazeSquare::enemy);
    const int enemy_frame{1};
    const int prisoner_frame{0};
    const auto measured = g.GetSprites(c, enemy_frame, prisoner_frame);
    const auto expected = { Sprite::enemy2 };
    BOOST_CHECK_EQUAL_COLLECTIONS(
      std::begin(expected), std::end(expected),
      std::begin(measured), std::end(measured)
    );
  }


  //std::copy(std::begin(measured), std::end(measured),
  // std::ostream_iterator<Sprite>(std::cerr, ", "));
}

BOOST_AUTO_TEST_CASE(maziak_player_sprites_show_if_the_player_has_a_sword)
{
  BOOST_CHECK_EQUAL(GetSpritePlayerDown(PlayerMove::none, false), Sprite::player_look_down);
  BOOST_CHECK_EQUAL(GetSpritePlayerDown(PlayerMove::none, true), Sprite::player_look_down_sword);
  BOOST_CHECK_EQUAL(GetSpritePlayerDown(PlayerMove::down1, false), Sprite::player_walk_down1);
  BOOST_CHECK_EQUAL(GetSpritePlayerDown(PlayerMove::down1, true), Sprite::player_walk_down_sword1);
  BOOST_CHECK_EQUAL(GetSpritePlayerDown(PlayerMove::down2, false), Sprite::player_walk_down2);
  BOOST_CHECK_EQUAL(GetSpritePlayerDown(PlayerMove::down2, true), Sprite::player_walk_down_sword2);
  BOOST_CHECK_EQUAL(GetSpritePlayerLeft(PlayerMove::none, false), Sprite::player_look_left);
  BOOST_CHECK_EQUAL(GetSpritePlayerLeft(PlayerMove::none, true), Sprite::player_look_left_sword);
  BOOST_CHECK_EQUAL(GetSpritePlayerLeft(PlayerMove::left1, false), Sprite::player_walk_left1);
  BOOST_CHECK_EQUAL(GetSpritePlayerLeft(PlayerMove::left1, true), Sprite::player_walk_left_sword1);
  BOOST_CHECK_EQUAL(GetSpritePlayerLeft(PlayerMove::left2, false), Sprite::player_walk_left2);
  BOOST_CHECK_EQUAL(GetSpritePlayerLeft(PlayerMove::left2, true), Sprite::player_walk_left_sword2);
  BOOST_CHECK_EQUAL(GetSpritePlayerRight(PlayerMove::none, false), Sprite::player_look_right);
  BOOST_CHECK_EQUAL(GetSpritePlayerRight(PlayerMove::none, true), Sprite::player_look_right_sword);
  BOOST_CHECK_EQUAL(GetSpritePlayerRight(PlayerMove::right1, false), Sprite::player_walk_right1);
  BOOST_CHECK_EQUAL(GetSpritePlayerRight(PlayerMove::right1, true), Sprite::player_walk_right_sword1);
  BOOST_CHECK_EQUAL(GetSpritePlayerRight(PlayerMove::right2, false), Sprite::player_walk_right2);
  BOOST_CHECK_EQUAL(GetSpritePlayerRight(PlayerMove::right2, true), Sprite::player_walk_right_sword2);
  BOOST_CHECK_EQUAL(GetSpritePlayerUp(PlayerMove::none, false), Sprite::player_look_up);
  BOOST_CHECK_EQUAL(GetSpritePlayerUp(PlayerMove::none, true), Sprite::player_look_up_sword);
  BOOST_CHECK_EQUAL(GetSpritePlayerUp(PlayerMove::up1, false), Sprite::player_walk_up1);
  BOOST_CHECK_EQUAL(GetSpritePlayerUp(PlayerMove::up1, true), Sprite::player_walk_up_sword1);
  BOOST_CHECK_EQUAL(GetSpritePlayerUp(PlayerMove::up2, false), Sprite::player_walk_up2);
  BOOST_CHECK_EQUAL(GetSpritePlayerUp(PlayerMove::up2, true), Sprite::player_walk_up_sword2);
}
