#ifndef ORDERED_VECTOR_H
#define ORDERED_VECTOR_H

#include "abstract_vector.h"
#include "ordered_container_iface.h"

class ordered_vector : public abstract_vector, public ordered_container_iface
{
public:
  void insert (ordered_value *val) override
  {
    if (!val)
      {
        fprintf (stderr, "Null element\n");
        return;
      }
    if (!reserve_one ())
      {
        delete val;
        return;
      }

    size_t first = 0, last = m_size;
    while (first < last)
      {
        size_t mid = first + (last - first) / 2;
        if (*val < *m_data[mid])
          last = mid;
        else
          first = mid + 1;
      }

    for (size_t i = m_size; i > first; --i)
      m_data[i] = m_data[i - 1];
    m_data[first] = val;
    ++m_size;
  }
};

#endif
