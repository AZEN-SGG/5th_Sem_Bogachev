#ifndef MY_DLIST_H
#define MY_DLIST_H

#include <cstddef>
#include <cstdio>
#include <utility>

template <typename T>
class my_dlist
{
public:
  my_dlist () = default;
  ~my_dlist () { clear (); }

  my_dlist (my_dlist &&rhs) noexcept { take (rhs); }

  my_dlist & operator= (my_dlist &&rhs) noexcept
  {
    if (this != &rhs)
      {
        clear ();
        take (rhs);
      }
    return *this;
  }

  size_t size () const { return m_size; }
  bool empty () const { return m_size == 0; }
  T & operator[] (size_t it) { return get_node (it)->val; }
  const T & operator[] (size_t it) const { return get_node (it)->val; }

  void push_back (T &&val) { insert_one (nullptr, std::move (val)); }
  void push_front (T &&val) { insert_one (m_head, std::move (val)); }

  void insert_at (my_dlist &&rhs, size_t pos)
  {
    if (pos > m_size || this == &rhs)
      {
        fprintf (stderr, "Invalid insertion\n");
        return;
      }
    if (!rhs.empty ())
      {
        link (pos == m_size ? nullptr : get_node (pos), rhs.m_head, rhs.m_tail);
        m_size += rhs.m_size;
        rhs.m_head = rhs.m_tail = nullptr;
        rhs.m_size = 0;
      }
  }

  void insert_front (my_dlist &&rhs) { insert_at (std::move (rhs), 0); }
  void insert_back (my_dlist &&rhs) { insert_at (std::move (rhs), m_size); }

  void erase (size_t start, size_t end) { cut_sublist (start, end); }

  size_t find (const T &val) const
  {
    size_t i = 0;
    for (node *p = m_head; p; p = p->next, ++i)
      if (p->val == val)
        return i;
    return (size_t)-1;
  }

  size_t rfind (const T &val) const
  {
    size_t i = m_size;
    for (node *p = m_tail; p; p = p->prev, --i)
      if (p->val == val)
        return i - 1;
    return (size_t)-1;
  }

  my_dlist cut_sublist (size_t start, size_t end)
  {
    my_dlist result;
    if (start > end || end > m_size)
      {
        fprintf (stderr, "Invalid range\n");
        return result;
      }
    if (start == end)
      return result;

    node *first = get_node (start), *last = get_node (end - 1);
    if (first->prev)
      first->prev->next = last->next;
    else
      m_head = last->next;
    if (last->next)
      last->next->prev = first->prev;
    else
      m_tail = first->prev;

    first->prev = last->next = nullptr;
    result.m_head = first;
    result.m_tail = last;
    result.m_size = end - start;
    m_size -= result.m_size;
    return result;
  }

private:
  struct node
  {
    T val;
    node *prev, *next;
  };

  node *m_head = nullptr, *m_tail = nullptr;
  size_t m_size = 0;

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

  void link (node *pos, node *first, node *last)
  {
    node *prev = pos ? pos->prev : m_tail;
    first->prev = prev;
    last->next = pos;
    if (prev)
      prev->next = first;
    else
      m_head = first;
    if (pos)
      pos->prev = last;
    else
      m_tail = last;
  }

  void insert_one (node *pos, T &&val)
  {
    node *p = new node {std::move (val), nullptr, nullptr};
    link (pos, p, p);
    ++m_size;
  }

  void take (my_dlist &rhs)
  {
    m_head = rhs.m_head;
    m_tail = rhs.m_tail;
    m_size = rhs.m_size;
    rhs.m_head = rhs.m_tail = nullptr;
    rhs.m_size = 0;
  }

  void clear ()
  {
    while (m_head)
      {
        node *next = m_head->next;
        delete m_head;
        m_head = next;
      }
    m_tail = nullptr;
    m_size = 0;
  }
};

#endif
