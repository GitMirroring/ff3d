#ifndef THREAD_STATIC_CENTER_HPP
#define THREAD_STATIC_CENTER_HPP

class ThreadStaticCenter
{
private:
  ThreadStaticCenter(const ThreadStaticCenter&);

public:
  ThreadStaticCenter();

  ~ThreadStaticCenter();
};

#endif // THREAD_STATIC_CENTER_HPP
