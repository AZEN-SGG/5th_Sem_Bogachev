#ifndef UNORDERED_CONTAINER_IFACE_H
#define UNORDERED_CONTAINER_IFACE_H

#include "linear_container_iface.h"

class unordered_container_iface : public linear_container_iface
{
public:
  virtual void push_back (ordered_value *val) = 0;
  virtual void do_bubble_sort () = 0;
  virtual void do_find_max_sort () = 0;
  virtual void do_quick_sort () = 0;
  virtual void do_heap_sort () = 0;
};

#endif
