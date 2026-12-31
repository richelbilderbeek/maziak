#ifndef MAZIAKBROWSER_H
#define MAZIAKBROWSER_H

#include <string>

namespace ribi {
namespace maziak {

///Open a URL in the default web browser of the user
/// @param url a trusted URL, as this function does not check it
/// @return true if the operating system has accepted this
bool OpenInBrowser(const std::string& url);

} //~namespace maziak
} //~namespace ribi

#endif // MAZIAKBROWSER_H
