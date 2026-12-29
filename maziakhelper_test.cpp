#include "maziakhelper.h"

#include <boost/test/unit_test.hpp>

using namespace ribi::maziak;

BOOST_AUTO_TEST_CASE(maziak_CamelCasify)
{
  BOOST_CHECK_EQUAL(CamelCasify("player_look_down_sword"), "playerLookDownSword");
}

BOOST_AUTO_TEST_CASE(maziak_CreateRandomSeed)
{
  const int a{CreateRandomSeed()};
  const int b{CreateRandomSeed()};
  const int c{CreateRandomSeed()};
  BOOST_CHECK(a >= 0);
  //It is close to impossible to have the same random number three times
  BOOST_CHECK(a != b || b != c);
}
