#ifndef UNORDERED_VECTOR_H
#define UNORDERED_VECTOR_H

#include "abstract_vector.h"
#include "heap_sort.h"
#include "unordered_container_iface.h"

class unordered_vector : public abstract_vector, public unordered_container_iface
{
public:
  bool erase (size_t start, size_t end) override
  {
    return abstract_vector::erase (start, end);
  }

  bool erase (ordered_value *val) override { return abstract_vector::erase (val); }

  ordered_value * operator[] (size_t it) const override
  {
    return abstract_vector::operator[] (it);
  }

  size_t size () const override { return m_size; }
  bool check_sorted () const override { return abstract_vector::check_sorted (); }

  void push_back (ordered_value *val) override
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

    m_data[m_size++] = val;
  }

  void do_bubble_sort () override
  {
    for (size_t end = m_size; end > 1; --end)
      {
        bool changed = false;
        for (size_t i = 1; i < end; ++i)
          if (*m_data[i] < *m_data[i - 1])
            {
              std::swap (m_data[i], m_data[i - 1]);
              changed = true;
            }
        if (!changed)
          break;
      }
  }

  void do_find_max_sort () override
  {
    for (size_t end = m_size; end > 1; --end)
      {
        size_t max = 0;
        for (size_t i = 1; i < end; ++i)
          if (*m_data[max] < *m_data[i])
            max = i;
        std::swap (m_data[max], m_data[end - 1]);
      }
  }

  void do_quick_sort () override { quick_sort (0, m_size); }
  void do_heap_sort () override { container_sort::heap_sort (m_data, m_size); }

private:
  void quick_sort (size_t first, size_t last)
  {
    while (last - first > 1)
      {
        ordered_value *pivot = m_data[first + (last - first) / 2];
        size_t left = first, i = first, right = last;
        while (i < right)
          {
            if (*m_data[i] < *pivot)
              std::swap (m_data[left++], m_data[i++]);
            else if (*pivot < *m_data[i])
              std::swap (m_data[i], m_data[--right]);
            else
              ++i;
          }

        if (left - first < last - right)
          {
            quick_sort (first, left);
            first = right;
          }
        else
          {
            quick_sort (right, last);
            last = left;
          }
      }
  }
};

#endif
