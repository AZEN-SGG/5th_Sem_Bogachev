#ifndef LINEAR_CONTAINER_IFACE_H
#define LINEAR_CONTAINER_IFACE_H

#include <cstddef>

#include "ordered_value.h"

class linear_container_iface
{
public:
  virtual ~linear_container_iface () = default;
  virtual bool erase (size_t start, size_t end) = 0;
  virtual bool erase (ordered_value *val) = 0;
  virtual ordered_value * operator[] (size_t it) const = 0;
  virtual size_t size () const = 0;
  virtual bool check_sorted () const = 0;
};

#endif
