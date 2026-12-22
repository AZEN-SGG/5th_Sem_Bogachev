#ifndef ABSTRACT_VECTOR_H
#define ABSTRACT_VECTOR_H

#include <cstdio>
#include <new>

#include "ordered_value.h"
#include "linear_container_iface.h"

class abstract_vector : public linear_container_iface
{
public:
  abstract_vector () = default;
  abstract_vector (const abstract_vector &) = delete;
  abstract_vector & operator= (const abstract_vector &) = delete;

  virtual ~abstract_vector ()
  {
    for (size_t i = 0; i < m_size; ++i)
      delete m_data[i];
    delete[] m_data;
  }

  bool erase (size_t start, size_t end) override
  {
    if (start > end || end > m_size)
      return false;
    if (start == end)
      return true;

    for (size_t i = start; i < end; ++i)
      delete m_data[i];
    for (size_t i = end; i < m_size; ++i)
      m_data[start++] = m_data[i];
    m_size = start;
    return true;
  }

  bool erase (ordered_value *val) override
  {
    if (!val)
      return false;

    size_t count = 0;
    ordered_value *key = nullptr;
    for (size_t i = 0; i < m_size; ++i)
      {
        ordered_value *p = m_data[i];
        if (!(*p == *val))
          m_data[count++] = p;
        else if (p == val)
          key = p;
        else
          delete p;
      }

    delete key;
    bool found = count != m_size;
    m_size = count;
    return found;
  }

  ordered_value * operator[] (size_t it) const override
  {
    return it < m_size ? m_data[it] : nullptr;
  }

  size_t size () const override { return m_size; }

  bool check_sorted () const override
  {
    for (size_t i = 1; i < m_size; ++i)
      if (*m_data[i] < *m_data[i - 1])
        return false;
    return true;
  }

protected:
  ordered_value **m_data = nullptr;
  size_t m_size = 0, m_capacity = 0;

  bool reserve_one ()
  {
    if (m_size < m_capacity)
      return true;

    size_t capacity = m_capacity ? 2 * m_capacity : 1;
    ordered_value **data = new (std::nothrow) ordered_value *[capacity];
    if (!data)
      {
        fprintf (stderr, "Not enough memory\n");
        return false;
      }

    for (size_t i = 0; i < m_size; ++i)
      data[i] = m_data[i];
    delete[] m_data;
    m_data = data;
    m_capacity = capacity;
    return true;
  }
};

#endif
