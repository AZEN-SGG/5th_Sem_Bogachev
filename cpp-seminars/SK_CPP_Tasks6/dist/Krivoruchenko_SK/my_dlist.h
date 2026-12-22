#ifndef MY_DLIST_H
#define MY_DLIST_H

#include <cstddef>
#include <cstdio>
#include <utility>

template <typename T>
class my_dlist
{
  struct node;

public:
  class iterator
  {
  public:
    iterator () = default;
    iterator (const iterator &) = default;
    iterator & operator= (const iterator &) = default;

    bool operator== (const iterator &rhs) const
    {
      return m_list == rhs.m_list && m_node == rhs.m_node;
    }

    bool operator!= (const iterator &rhs) const { return !(*this == rhs); }

    bool operator< (const iterator &rhs) const
    {
      return m_pos < rhs.m_pos;
    }

    bool operator> (const iterator &rhs) const { return rhs < *this; }
    bool operator<= (const iterator &rhs) const { return !(rhs < *this); }
    bool operator>= (const iterator &rhs) const { return !(*this < rhs); }

    T & operator* () const { return m_node->val; }

    iterator & operator++ ()
    {
      m_node = m_node->next;
      ++m_pos;
      return *this;
    }

    iterator operator++ (int)
    {
      iterator tmp (*this);
      ++*this;
      return tmp;
    }

    iterator & operator-- ()
    {
      m_node = m_node ? m_node->prev : m_list->m_tail;
      --m_pos;
      return *this;
    }

    iterator operator-- (int)
    {
      iterator tmp (*this);
      --*this;
      return tmp;
    }

  private:
    friend class my_dlist;

    const my_dlist *m_list = nullptr;
    node *m_node = nullptr;
    size_t m_pos = 0;

    iterator (const my_dlist *list, node *p, size_t pos)
        : m_list (list), m_node (p), m_pos (pos) {}
  };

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

  iterator begin () { return iterator (this, m_head, 0); }
  iterator end () { return iterator (this, nullptr, m_size); }

  T & operator[] (size_t it) { return get_node (it)->val; }
  const T & operator[] (size_t it) const { return get_node (it)->val; }

  void push_back (T &&val) { insert_one (nullptr, std::move (val)); }
  void push_front (T &&val) { insert_one (m_head, std::move (val)); }

  void insert_at (my_dlist &&rhs, iterator pos)
  {
    if (pos.m_list != this || this == &rhs)
      {
        fprintf (stderr, "Invalid insertion\n");
        return;
      }
    if (!rhs.empty ())
      {
        link (pos.m_node, rhs.m_head, rhs.m_tail);
        m_size += rhs.m_size;
        rhs.m_head = rhs.m_tail = nullptr;
        rhs.m_size = 0;
      }
  }

  void insert_front (my_dlist &&rhs) { insert_at (std::move (rhs), begin ()); }
  void insert_back (my_dlist &&rhs) { insert_at (std::move (rhs), end ()); }

  void erase (iterator start, iterator end)
  {
    if (start.m_list != this || end.m_list != this || start > end)
      {
        fprintf (stderr, "Invalid range\n");
        return;
      }
    if (start == end)
      return;

    node *p = start.m_node, *prev = p->prev;
    if (prev)
      prev->next = end.m_node;
    else
      m_head = end.m_node;
    if (end.m_node)
      end.m_node->prev = prev;
    else
      m_tail = prev;

    while (p != end.m_node)
      {
        node *next = p->next;
        delete p;
        p = next;
        --m_size;
      }
  }

  iterator find (const T &val) const
  {
    size_t i = 0;
    for (node *p = m_head; p; p = p->next, ++i)
      if (p->val == val)
        return iterator (this, p, i);
    return iterator (this, nullptr, m_size);
  }

  iterator rfind (const T &val) const
  {
    size_t i = m_size;
    for (node *p = m_tail; p; p = p->prev, --i)
      if (p->val == val)
        return iterator (this, p, i - 1);
    return iterator (this, nullptr, m_size);
  }

private:
  struct node
  {
    T val;
    node *prev = nullptr, *next = nullptr;

    explicit node (T &&value) : val (std::move (value)) {}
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
    node *p = new node (std::move (val));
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
