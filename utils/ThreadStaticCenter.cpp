#include <ThreadStaticCenter.hpp>
#include <ThreadStaticBase.hpp>
#include <StreamCenter.hpp>

#include <config.h>

#ifdef HAVE_PTHREAD
#include <pthread.h>
#endif // HAVE_PTHREAD

ThreadStaticCenter::ThreadStaticCenter()
{
  ;
}

ThreadStaticCenter::~ThreadStaticCenter()
{
  ;
}
