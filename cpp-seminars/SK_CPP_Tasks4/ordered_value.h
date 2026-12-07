#ifndef ORDERED_VALUE_H
#define ORDERED_VALUE_H

class ordered_value
{
public:
  virtual ~ordered_value () = default;
  virtual bool operator< (ordered_value &rhs) = 0;
  virtual bool operator== (ordered_value &rhs) = 0;
};

#endif
