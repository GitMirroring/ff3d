#ifndef FF_BUILTIN_THREAD_HPP
#define FF_BUILTIN_THREAD_HPP

#include <config.h>

#ifndef HAVE_GUI_LIBS

#include <ThreadStaticCenter.hpp>

#include <Thread.hpp>

#include <iostream>

/**
 * @file   FFBuiltinThread.hpp
 * @author Stephane Del Pino
 * @date   Wed Dec  1 20:33:18 2004
 * 
 * @brief  Main ff3d thread class
 * 
 */
class FFBuiltinThread
  : public Thread
{
private:
  std::istream* __in;	/**< the stream to process */

  /** 
   * The threaded member function
   * @note this function is private, so it is not used drectly
   */
  void run();

public:

  /**
   * Forbidden copy constructor
   * 
   */
  FFBuiltinThread(const FFBuiltinThread&);  


  void setInput(std::istream& fin);

  /** 
   * Constructor
   * 
   */
  FFBuiltinThread();

  /** 
   * Destructor
   * 
   */
  virtual ~FFBuiltinThread();
};

#endif // HAVE_GUI_LIBS

#endif // FF_BUILTIN_THREAD_HPP
