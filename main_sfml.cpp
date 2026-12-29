#include <exception>
#include <iostream>
#include <string>

#include "sfmlmaziakapp.h"

int main(int argc, char * argv[])
{
  try
  {
    ribi::maziak::SfmlApp app(ribi::maziak::FindResourcesFolder(argv[0]));
    if (argc == 2 && std::string(argv[1]) == "--profile")
    {
      app.Profile(10.0);
      return 0;
    }
    app.Exec();
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << '\n';
    return 1;
  }
}
