#ifndef ABSTRACT_DLIST_H
#define ABSTRACT_DLIST_H

#include <cstdio>
#include <new>

#include "ordered_value.h"
#include "linear_container_iface.h"

class abstract_dlist : public linear_container_iface
{
public:
  abstract_dlist () = default;
  abstract_dlist (const abstract_dlist &) = delete;
  abstract_dlist & operator= (const abstract_dlist &) = delete;
  virtual ~abstract_dlist () { erase (0, m_size); }

  bool erase (size_t start, size_t end) override
  {
    if (start > end || end > m_size)
      return false;
    if (start == end)
      return true;

    node *p = get_node (start);
    for (size_t i = start; i < end; ++i)
      {
        node *next = p->next;
        delete p->val;
        unlink (p);
        p = next;
      }
    return true;
  }

  bool erase (ordered_value *val) override
  {
    if (!val)
      return false;

    size_t count = m_size;
    ordered_value *key = nullptr;
    for (node *p = m_head; p;)
      {
        node *next = p->next;
        if (*p->val == *val)
          {
            if (p->val == val)
              key = val;
            else
              delete p->val;
            unlink (p);
          }
        p = next;
      }
    delete key;
    return count != m_size;
  }

  ordered_value * operator[] (size_t it) const override
  {
    return it < m_size ? get_node (it)->val : nullptr;
  }

  size_t size () const override { return m_size; }

  bool check_sorted () const override
  {
    for (node *p = m_head; p && p->next; p = p->next)
      if (*p->next->val < *p->val)
        return false;
    return true;
  }

protected:
  struct node
  {
    ordered_value *val;
    node *prev, *next;
  };

  node *m_head = nullptr, *m_tail = nullptr;
  size_t m_size = 0;

  void insert_before (node *pos, ordered_value *val)
  {
    node *prev = pos ? pos->prev : m_tail;
    node *p = new (std::nothrow) node {val, prev, pos};
    if (!p)
      {
        fprintf (stderr, "Not enough memory\n");
        delete val;
        return;
      }

    if (prev)
      prev->next = p;
    else
      m_head = p;
    if (pos)
      pos->prev = p;
    else
      m_tail = p;
    ++m_size;
  }

private:
  node * get_node (size_t it) const
  {
    if (it < m_size / 2)
      {
        node *p = m_head;
        for (size_t i = 0; i < it; ++i)
          p = p->next;
        return p;
      }

    node *p = m_tail;
    for (size_t i = m_size - 1; i > it; --i)
      p = p->prev;
    return p;
  }

  void unlink (node *p)
  {
    if (p->prev)
      p->prev->next = p->next;
    else
      m_head = p->next;
    if (p->next)
      p->next->prev = p->prev;
    else
      m_tail = p->prev;
    delete p;
    --m_size;
  }
};

#endif
