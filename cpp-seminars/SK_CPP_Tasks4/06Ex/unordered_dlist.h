#ifndef UNORDERED_DLIST_H
#define UNORDERED_DLIST_H

#include "abstract_dlist.h"
#include "heap_sort.h"
#include "unordered_container_iface.h"

class unordered_dlist : public abstract_dlist, public unordered_container_iface
{
public:
  bool erase (size_t start, size_t end) override
  {
    return abstract_dlist::erase (start, end);
  }

  bool erase (ordered_value *val) override { return abstract_dlist::erase (val); }

  ordered_value * operator[] (size_t it) const override
  {
    return abstract_dlist::operator[] (it);
  }

  size_t size () const override { return m_size; }
  bool check_sorted () const override { return abstract_dlist::check_sorted (); }

  void push_back (ordered_value *val) override
  {
    if (!val)
      {
        fprintf (stderr, "Null element\n");
        return;
      }

    insert_before (nullptr, val);
  }

  void do_bubble_sort () override
  {
    for (node *end = m_tail; end && end != m_head; end = end->prev)
      {
        bool changed = false;
        for (node *p = m_head; p != end; p = p->next)
          if (*p->next->val < *p->val)
            {
              std::swap (p->val, p->next->val);
              changed = true;
            }
        if (!changed)
          break;
      }
  }

  void do_find_max_sort () override
  {
    for (node *end = m_tail; end && end != m_head; end = end->prev)
      {
        node *max = end;
        for (node *p = m_head; p != end; p = p->next)
          if (*max->val < *p->val)
            max = p;
        std::swap (max->val, end->val);
      }
  }

  void do_quick_sort () override
  {
    chain list {m_head, m_tail, m_size};
    quick_sort (list);
    m_head = list.head;
    m_tail = list.tail;
  }

  void do_heap_sort () override
  {
    if (m_size < 2)
      return;

    ordered_value **data = new (std::nothrow) ordered_value *[m_size];
    if (!data)
      {
        fprintf (stderr, "Not enough memory\n");
        return;
      }

    size_t i = 0;
    for (node *p = m_head; p; p = p->next)
      data[i++] = p->val;
    container_sort::heap_sort (data, m_size);
    i = 0;
    for (node *p = m_head; p; p = p->next)
      p->val = data[i++];
    delete[] data;
  }

private:
  struct chain
  {
    node *head, *tail;
    size_t size;

    void append (chain rhs)
    {
      if (!rhs.head)
        return;
      if (tail)
        tail->next = rhs.head;
      else
        head = rhs.head;
      rhs.head->prev = tail;
      tail = rhs.tail;
      size += rhs.size;
    }
  };

  static void quick_sort (chain &list)
  {
    chain prefix {}, suffix {};
    while (list.size > 1)
      {
        node *mid = list.head;
        for (size_t i = 0; i < list.size / 2; ++i)
          mid = mid->next;
        ordered_value *pivot = mid->val;

        chain left {}, equal {}, right {};
        for (node *p = list.head; p;)
          {
            node *next = p->next;
            p->next = nullptr;
            if (*p->val < *pivot)
              left.append ({p, p, 1});
            else if (*pivot < *p->val)
              right.append ({p, p, 1});
            else
              equal.append ({p, p, 1});
            p = next;
          }

        if (left.size < right.size)
          {
            quick_sort (left);
            prefix.append (left);
            prefix.append (equal);
            list = right;
          }
        else
          {
            quick_sort (right);
            equal.append (right);
            equal.append (suffix);
            suffix = equal;
            list = left;
          }
      }
    prefix.append (list);
    prefix.append (suffix);
    list = prefix;
  }
};

#endif
