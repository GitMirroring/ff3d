#include <ThreadStaticCenter.hpp>
#include <ThreadStaticBase.hpp>
#include <StreamCenter.hpp>

#include <config.h>

#ifdef HAVE_PTHREAD
#include <pthread.h>
#endif // HAVE_PTHREAD

#include <Information.hpp>
#include <ParameterCenter.hpp>

ThreadStaticCenter::ThreadStaticCenter()
{
  /// Language utils
  Information::create();
  ParameterCenter::create();
}

ThreadStaticCenter::~ThreadStaticCenter()
{
  /// Language utils
  ParameterCenter::destroy();
  Information::destroy();
}
