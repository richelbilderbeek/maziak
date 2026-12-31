#include "maziakbrowser.h"

#ifdef _WIN32
#include <windows.h>
#include <shellapi.h>
#else
#include <cstdlib>
#endif // _WIN32

bool ribi::maziak::OpenInBrowser(const std::string& url)
{
  #ifdef _WIN32
  //A value above 32 is a success
  return reinterpret_cast<INT_PTR>(
    ShellExecuteA(nullptr, "open", url.c_str(), nullptr, nullptr, SW_SHOWNORMAL)
  ) > 32;
  #else
  //In the background, so that the game goes on
  return std::system(("xdg-open '" + url + "' > /dev/null 2>&1 &").c_str()) == 0;
  #endif // _WIN32
}
