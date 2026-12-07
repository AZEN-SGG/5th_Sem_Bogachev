#ifndef HEAP_SORT_H
#define HEAP_SORT_H

#include <cstddef>
#include <utility>

#include "ordered_value.h"

namespace container_sort
{
  inline void
  sift (ordered_value **data, size_t i, size_t count)
  {
    while (i < count / 2)
      {
        size_t child = 2 * i + 1;
        if (child + 1 < count && *data[child] < *data[child + 1])
          ++child;
        if (!(*data[i] < *data[child]))
          break;

        std::swap (data[i], data[child]);
        i = child;
      }
  }

  inline void
  heap_sort (ordered_value **data, size_t count)
  {
    for (size_t i = count / 2; i > 0; --i)
      sift (data, i - 1, count);
    while (count > 1)
      {
        std::swap (data[0], data[--count]);
        sift (data, 0, count);
      }
  }
}

#endif
