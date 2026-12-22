#ifndef MY_VECTOR_H
#define MY_VECTOR_H

#include <cstddef>
#include <cstdio>
#include <memory>
#include <new>
#include <type_traits>
#include <utility>

template <typename T>
class my_vector
{
public:
  class iterator
  {
  public:
    iterator () = default;
    iterator (const iterator &) = default;
    iterator & operator= (const iterator &) = default;

    bool operator== (const iterator &rhs) const
    {
      return m_data == rhs.m_data && m_pos == rhs.m_pos;
    }

    bool operator!= (const iterator &rhs) const { return !(*this == rhs); }

    bool operator< (const iterator &rhs) const
    {
      return m_pos < rhs.m_pos;
    }

    bool operator> (const iterator &rhs) const { return rhs < *this; }
    bool operator<= (const iterator &rhs) const { return !(rhs < *this); }
    bool operator>= (const iterator &rhs) const { return !(*this < rhs); }

    T & operator* () const { return m_data[m_pos]; }
    T & operator[] (size_t index) const { return m_data[m_pos + index]; }

    iterator & operator++ ()
    {
      ++m_pos;
      return *this;
    }

    iterator operator++ (int)
    {
      iterator tmp (*this);
      ++*this;
      return tmp;
    }

    iterator & operator-- ()
    {
      --m_pos;
      return *this;
    }

    iterator operator-- (int)
    {
      iterator tmp (*this);
      --*this;
      return tmp;
    }

  private:
    friend class my_vector;

    T *m_data = nullptr;
    size_t m_pos = 0;

    iterator (T *data, size_t pos) : m_data (data), m_pos (pos) {}
  };

  my_vector () = default;
  ~my_vector () { clear (); }

  my_vector (my_vector &&rhs) noexcept { take (rhs); }

  my_vector & operator= (my_vector &&rhs) noexcept
  {
    if (this != &rhs)
      {
        clear ();
        take (rhs);
      }
    return *this;
  }

  size_t size () const { return m_size; }
  bool empty () const { return m_size == 0; }

  iterator begin () { return iterator (m_data, 0); }
  iterator end () { return iterator (m_data, m_size); }

  T & operator[] (size_t it) { return m_data[it]; }
  const T & operator[] (size_t it) const { return m_data[it]; }

  void push_back (T &&val)
  {
    if (m_size < m_capacity)
      {
        append (val);
        return;
      }

    my_vector tmp;
    tmp.allocate (capacity_for (1));
    T last (std::move (val));
    for (size_t i = 0; i < m_size; ++i)
      tmp.append (m_data[i]);
    tmp.append (last);
    *this = std::move (tmp);
  }

  void insert_at (my_vector &&rhs, size_t pos)
  {
    if (pos > m_size || this == &rhs)
      {
        fprintf (stderr, "Invalid insertion\n");
        return;
      }
    if (rhs.empty ())
      return;
    if (empty ())
      {
        *this = std::move (rhs);
        return;
      }

    size_t count = rhs.m_size;
    if (count <= m_capacity - m_size
        && std::is_nothrow_move_constructible<T>::value)
      {
        for (size_t i = m_size; i > pos; --i)
          {
            ::new (m_data + i - 1 + count) T (std::move (m_data[i - 1]));
            m_data[i - 1].~T ();
          }
        for (size_t i = 0; i < count; ++i)
          ::new (m_data + pos + i) T (std::move (rhs.m_data[i]));
        m_size += count;
      }
    else
      {
        my_vector tmp;
        tmp.allocate (capacity_for (count));
        for (size_t i = 0; i < pos; ++i)
          tmp.append (m_data[i]);
        for (size_t i = 0; i < count; ++i)
          tmp.append (rhs.m_data[i]);
        for (size_t i = pos; i < m_size; ++i)
          tmp.append (m_data[i]);
        *this = std::move (tmp);
      }
    rhs.clear ();
  }

  void insert_front (my_vector &&rhs) { insert_at (std::move (rhs), 0); }
  void insert_back (my_vector &&rhs) { insert_at (std::move (rhs), m_size); }

  void erase (iterator first, iterator last)
  {
    if (first.m_data != m_data || last.m_data != m_data || first > last)
      {
        fprintf (stderr, "Invalid range\n");
        return;
      }

    size_t start = first.m_pos, end = last.m_pos;
    if (start == end)
      return;
    if (end < m_size && !std::is_nothrow_move_constructible<T>::value)
      {
        my_vector tmp;
        tmp.allocate (m_size - (end - start));
        for (size_t i = 0; i < start; ++i)
          tmp.append (m_data[i]);
        for (size_t i = end; i < m_size; ++i)
          tmp.append (m_data[i]);
        *this = std::move (tmp);
        return;
      }

    for (size_t i = start; i < end; ++i)
      m_data[i].~T ();
    for (size_t i = end; i < m_size; ++i)
      {
        ::new (m_data + start + (i - end)) T (std::move (m_data[i]));
        m_data[i].~T ();
      }
    m_size -= end - start;
  }

  iterator find (const T &val) const
  {
    for (size_t i = 0; i < m_size; ++i)
      if (m_data[i] == val)
        return iterator (m_data, i);
    return iterator (m_data, m_size);
  }

  iterator rfind (const T &val) const
  {
    for (size_t i = m_size; i > 0; --i)
      if (m_data[i - 1] == val)
        return iterator (m_data, i - 1);
    return iterator (m_data, m_size);
  }

private:
  T *m_data = nullptr;
  size_t m_size = 0, m_capacity = 0;

  size_t capacity_for (size_t extra) const
  {
    if (extra <= m_capacity - m_size)
      return m_capacity;
    size_t capacity = 2 * m_capacity;
    return capacity > m_size + extra ? capacity : m_size + extra;
  }

  void allocate (size_t capacity)
  {
    m_data = std::allocator<T> ().allocate (capacity);
    m_capacity = capacity;
  }

  void append (T &val)
  {
    ::new (m_data + m_size) T (std::move (val));
    ++m_size;
  }

  void clear ()
  {
    while (m_size)
      m_data[--m_size].~T ();
    if (m_data)
      std::allocator<T> ().deallocate (m_data, m_capacity);
    m_data = nullptr;
    m_capacity = 0;
  }

  void take (my_vector &rhs)
  {
    m_data = rhs.m_data;
    m_size = rhs.m_size;
    m_capacity = rhs.m_capacity;
    rhs.m_data = nullptr;
    rhs.m_size = rhs.m_capacity = 0;
  }
};

#endif
