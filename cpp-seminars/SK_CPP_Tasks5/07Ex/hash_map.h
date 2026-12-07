#ifndef HASH_MAP_H
#define HASH_MAP_H

#include <cstddef>
#include <stdexcept>
#include <utility>

template <typename key_type, typename value_type, typename hash_func>
class hash_map
{
public:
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

  const value_type & at (const key_type &it) const
  {
    const node *p = find_node (it);
    if (!p)
      throw std::out_of_range ("Key not found");
    return p->val;
  }

  value_type & at (const key_type &it)
  {
    node *p = find_node (it);
    if (!p)
      throw std::out_of_range ("Key not found");
    return p->val;
  }

  value_type & operator[] (const key_type &it)
  {
    size_t index = hash_func () (it);
    node **place = locate (it, index);
    if (!*place)
      {
        *place = new node {it, {}, nullptr};
        ++m_size;
      }
    return (*place)->val;
  }

  bool insert (key_type &&it, value_type &&what)
  {
    size_t index = hash_func () (it);
    node **place = locate (it, index);
    if (*place)
      return false;
    *place = new node {std::move (it), std::move (what), nullptr};
    ++m_size;
    return true;
  }

  bool erase (const key_type &it)
  {
    node **place = locate (it, hash_func () (it));
    node *p = *place;
    if (!p)
      return false;
    *place = p->next;
    delete p;
    --m_size;
    return true;
  }

  size_t count_eq_hash (const key_type &it) const
  {
    size_t count = 0;
    for (node *p = m_table[hash_func () (it)]; p; p = p->next)
      ++count;
    return count;
  }

private:
  struct node
  {
    key_type key;
    value_type val;
    node *next;
  };

  node *m_table[256] {};
  size_t m_size = 0;

  node ** locate (const key_type &it, size_t index)
  {
    node **place = m_table + index;
    while (*place && !((*place)->key == it))
      place = &(*place)->next;
    return place;
  }

  node * find_node (const key_type &it) const
  {
    node *p = m_table[hash_func () (it)];
    while (p && !(p->key == it))
      p = p->next;
    return p;
  }

  void clear ()
  {
    for (size_t i = 0; i < 256; ++i)
      while (m_table[i])
        {
          node *p = m_table[i];
          m_table[i] = p->next;
          delete p;
        }
    m_size = 0;
  }

  void take (hash_map &rhs)
  {
    for (size_t i = 0; i < 256; ++i)
      {
        m_table[i] = rhs.m_table[i];
        rhs.m_table[i] = nullptr;
      }
    m_size = rhs.m_size;
    rhs.m_size = 0;
  }
};

#endif
