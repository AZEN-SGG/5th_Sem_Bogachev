#ifndef ORDERED_CONTAINER_IFACE_H
#define ORDERED_CONTAINER_IFACE_H

#include "ordered_value.h"

class ordered_container_iface
{
public:
  virtual ~ordered_container_iface () = default;
  virtual void insert (ordered_value *val) = 0;
};

#endif
