#include <StreamCenter.hpp>
#include <FFThread.hpp>

void FFThread::run()
{
  fferr(0) << "Starting new ff3d main thread\n";
  sleep(10);
  fferr(0) << "Finishing\n";
}

FFThread::FFThread(const std::string& filename)
  : __filename(filename)
{
  ;
}

FFThread::~FFThread()
{
  fferr(0) << "main thread finished\n";
}
