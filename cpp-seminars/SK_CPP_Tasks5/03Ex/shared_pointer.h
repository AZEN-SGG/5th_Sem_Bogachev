#ifndef SHARED_POINTER_H
#define SHARED_POINTER_H

#include <cstddef>
#include <cstdio>
#include <new>

template <typename T>
class shared_pointer
{
public:
  shared_pointer () = default;
  explicit shared_pointer (T *pointer) : m_pointer (pointer)
  {
    if (pointer)
      {
        m_count = new (std::nothrow) size_t (1);
        if (!m_count)
          {
            delete m_pointer;
            m_pointer = nullptr;
            fprintf (stderr, "Not enough memory\n");
          }
      }
  }
  ~shared_pointer () { clear (); }

  shared_pointer (const shared_pointer &rhs)
      : m_pointer (rhs.m_pointer), m_count (rhs.m_count)
  {
    if (m_count)
      ++*m_count;
  }

  shared_pointer & operator= (const shared_pointer &rhs)
  {
    if (this != &rhs)
      {
        clear ();
        m_pointer = rhs.m_pointer;
        m_count = rhs.m_count;
        if (m_count)
          ++*m_count;
      }
    return *this;
  }

  shared_pointer (shared_pointer &&rhs) noexcept
      : m_pointer (rhs.m_pointer), m_count (rhs.m_count)
  {
    rhs.m_pointer = nullptr;
    rhs.m_count = nullptr;
  }

  shared_pointer & operator= (shared_pointer &&rhs) noexcept
  {
    if (this != &rhs)
      {
        clear ();
        m_pointer = rhs.m_pointer;
        rhs.m_pointer = nullptr;
        m_count = rhs.m_count;
        rhs.m_count = nullptr;
      }
    return *this;
  }

  T * get () const { return m_pointer; }
  T & operator* () const { return *m_pointer; }
  T * operator-> () const { return m_pointer; }
  size_t use_count () const { return m_count ? *m_count : 0; }

private:
  T *m_pointer = nullptr;
  size_t *m_count = nullptr;

  void clear ()
  {
    if (m_count && --*m_count == 0)
      {
        delete m_pointer;
        delete m_count;
      }
  }
};

#endif
