#ifndef CONSOLE_HPP
#define CONSOLE_HPP

#include <Stringify.hpp>
#include <ThreadStaticBase.hpp>

#include <string>

#include <config.h>

#ifdef HAVE_GUI_LIBS
class QTextEdit;
#endif // HAVE_GUI_LIBS

class Console
  : public ThreadStaticBase<Console>
{
private:
#ifdef HAVE_GUI_LIBS
  QTextEdit* __console;
#endif // HAVE_GUI_LIBS

  std::stringstream* __std_buffer;
  std::stringstream* __error_buffer;

  void _writeStd(std::string output);
  void _writeError(std::string output);

public:
#ifdef HAVE_GUI_LIBS
  void setConsole(QTextEdit* console);
#endif // HAVE_GUI_LIBS

  template <typename T>
  void writeStd(const T& t)
  {
    this->_writeStd(stringify(t));
  }

  template <typename T>
  void writeError(const T& t)
  {
    this->_writeError(stringify(t));
  }

  Console();
  ~Console();
};

#endif // CONSOLE_HPP
