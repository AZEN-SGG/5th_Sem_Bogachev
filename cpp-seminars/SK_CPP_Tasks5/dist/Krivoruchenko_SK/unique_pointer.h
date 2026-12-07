#ifndef UNIQUE_POINTER_H
#define UNIQUE_POINTER_H

template <typename T>
class unique_pointer
{
public:
  unique_pointer () = default;
  explicit unique_pointer (T *pointer) : m_pointer (pointer) {}
  ~unique_pointer () { delete m_pointer; }

  unique_pointer (const unique_pointer &) = delete;
  unique_pointer & operator= (const unique_pointer &) = delete;

  unique_pointer (unique_pointer &&rhs) noexcept
      : m_pointer (rhs.m_pointer)
  {
    rhs.m_pointer = nullptr;
  }

  unique_pointer & operator= (unique_pointer &&rhs) noexcept
  {
    if (this != &rhs)
      {
        delete m_pointer;
        m_pointer = rhs.m_pointer;
        rhs.m_pointer = nullptr;
      }
    return *this;
  }

  T * get () const { return m_pointer; }
  T & operator* () const { return *m_pointer; }
  T * operator-> () const { return m_pointer; }


private:
  T *m_pointer = nullptr;
};

#endif
