#ifndef HASH_MAP_H
#define HASH_MAP_H

#include <cstddef>
#include <stdexcept>
#include <utility>

template <typename key_type, typename value_type, typename hash_func>
class hash_map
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
      return m_map == rhs.m_map && m_node == rhs.m_node;
    }

    bool operator!= (const iterator &rhs) const { return !(*this == rhs); }

    bool operator< (const iterator &rhs) const
    {
      if (m_index != rhs.m_index)
        return m_index < rhs.m_index;
      if (m_node == rhs.m_node)
        return false;
      for (node *p = m_node; p; p = p->next)
        if (p == rhs.m_node)
          return true;
      return false;
    }

    bool operator> (const iterator &rhs) const { return rhs < *this; }
    bool operator<= (const iterator &rhs) const { return !(rhs < *this); }
    bool operator>= (const iterator &rhs) const { return !(*this < rhs); }

    std::pair<key_type, value_type> & operator* () const
    {
      return m_node->val;
    }

    iterator & operator++ ()
    {
      m_node = m_node->next;
      if (!m_node)
        {
          ++m_index;
          next_bucket ();
        }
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
      if (m_node && m_node->prev)
        m_node = m_node->prev;
      else
        {
          while (m_index > 0)
            {
              --m_index;
              m_node = m_map->m_table[m_index].tail;
              if (m_node)
                break;
            }
        }
      return *this;
    }

    iterator operator-- (int)
    {
      iterator tmp (*this);
      --*this;
      return tmp;
    }

  private:
    friend class hash_map;

    const hash_map *m_map = nullptr;
    node *m_node = nullptr;
    size_t m_index = 0;

    iterator (const hash_map *map, size_t index) : m_map (map), m_index (index)
    {
      next_bucket ();
    }

    void next_bucket ()
    {
      while (m_index < 256 && !m_map->m_table[m_index].head)
        ++m_index;
      m_node = m_index < 256 ? m_map->m_table[m_index].head : nullptr;
    }
  };

  hash_map () = default;
  ~hash_map () { clear (); }

  hash_map (hash_map &&rhs) noexcept { take (rhs); }

  hash_map & operator= (hash_map &&rhs) noexcept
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

  iterator begin () { return iterator (this, 0); }
  iterator end () { return iterator (this, 256); }

  const value_type & at (const key_type &it) const
  {
    const node *p = find_node (m_table[hash_func () (it)], it);
    if (!p)
      throw std::out_of_range ("Key not found");
    return p->val.second;
  }

  value_type & at (const key_type &it)
  {
    node *p = find_node (m_table[hash_func () (it)], it);
    if (!p)
      throw std::out_of_range ("Key not found");
    return p->val.second;
  }

  value_type & operator[] (const key_type &it)
  {
    bucket &b = m_table[hash_func () (it)];
    node *p = find_node (b, it);
    if (!p)
      {
        p = new node (it, b.tail);
        append (b, p);
      }
    return p->val.second;
  }

  bool insert (key_type &&it, value_type &&what)
  {
    bucket &b = m_table[hash_func () (it)];
    if (find_node (b, it))
      return false;

    node *p = new node (std::move (it), std::move (what), b.tail);
    append (b, p);
    return true;
  }

  bool erase (const key_type &it)
  {
    bucket &b = m_table[hash_func () (it)];
    node *p = find_node (b, it);
    if (!p)
      return false;

    if (p->prev)
      p->prev->next = p->next;
    else
      b.head = p->next;
    if (p->next)
      p->next->prev = p->prev;
    else
      b.tail = p->prev;
    delete p;
    --m_size;
    return true;
  }

private:
  struct node
  {
    std::pair<key_type, value_type> val;
    node *prev, *next = nullptr;

    node (const key_type &key, node *p) : val (key, value_type ()), prev (p) {}

    node (key_type &&key, value_type &&value, node *p)
        : val (std::move (key), std::move (value)), prev (p) {}
  };

  struct bucket
  {
    node *head = nullptr, *tail = nullptr;
  };

  bucket m_table[256];
  size_t m_size = 0;

  static node * find_node (const bucket &b, const key_type &it)
  {
    for (node *p = b.head; p; p = p->next)
      if (p->val.first == it)
        return p;
    return nullptr;
  }

  void append (bucket &b, node *p)
  {
    if (b.tail)
      b.tail->next = p;
    else
      b.head = p;
    b.tail = p;
    ++m_size;
  }

  void clear ()
  {
    for (size_t i = 0; i < 256; ++i)
      {
        bucket &b = m_table[i];
        while (b.head)
          {
            node *p = b.head;
            b.head = p->next;
            delete p;
          }
        b.tail = nullptr;
      }
    m_size = 0;
  }

  void take (hash_map &rhs)
  {
    for (size_t i = 0; i < 256; ++i)
      {
        m_table[i] = rhs.m_table[i];
        rhs.m_table[i] = {};
      }
    m_size = rhs.m_size;
    rhs.m_size = 0;
  }
};

#endif
