#include "maziakhelper.h"

#include <limits>
#include <random>

std::string ribi::maziak::CamelCasify(const std::string& s) noexcept
{
  std::string t;
  const auto sz = s.size();
  for(auto i = 0u; i!=sz;++i)
  {
    const char c = s[i];
    if (s[i] == '_')
    {
      assert(i + 1 < s.size());
      ++i;
      const char d = std::toupper(s[i]);
      t += d;
    }
    else
    {
      t += c;
    }
  }
  return t;
}


int ribi::maziak::CreateRandomSeed()
{
  std::random_device device;
  std::uniform_int_distribution<int> distribution(0, std::numeric_limits<int>::max());
  return distribution(device);
}
