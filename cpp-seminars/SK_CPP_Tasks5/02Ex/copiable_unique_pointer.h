#ifndef COPIABLE_UNIQUE_POINTER_H
#define COPIABLE_UNIQUE_POINTER_H

template <typename T>
class copiable_unique_pointer
{
public:
  copiable_unique_pointer () = default;
  explicit copiable_unique_pointer (T *pointer) : m_pointer (pointer) {}
  ~copiable_unique_pointer () { delete m_pointer; }

  copiable_unique_pointer (const copiable_unique_pointer &rhs)
      : m_pointer (rhs.m_pointer ? new T (*rhs.m_pointer) : nullptr) {}

  copiable_unique_pointer & operator= (const copiable_unique_pointer &rhs)
  {
    if (this != &rhs)
      {
        T *p = rhs.m_pointer ? new T (*rhs.m_pointer) : nullptr;
        delete m_pointer;
        m_pointer = p;
      }
    return *this;
  }

  copiable_unique_pointer (copiable_unique_pointer &&rhs) noexcept
      : m_pointer (rhs.m_pointer)
  {
    rhs.m_pointer = nullptr;
  }

  copiable_unique_pointer & operator= (copiable_unique_pointer &&rhs) noexcept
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
