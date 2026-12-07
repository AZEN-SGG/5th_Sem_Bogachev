#ifndef ORDERED_DLIST_H
#define ORDERED_DLIST_H

#include "abstract_dlist.h"
#include "ordered_container_iface.h"

class ordered_dlist : public abstract_dlist, public ordered_container_iface
{
public:
  void insert (ordered_value *val) override
  {
    if (!val)
      {
        fprintf (stderr, "Null element\n");
        return;
      }

    node *pos = nullptr;
    if (m_tail && *val < *m_tail->val)
      {
        pos = m_head;
        while (!(*val < *pos->val))
          pos = pos->next;
      }
    insert_before (pos, val);
  }
};

#endif
