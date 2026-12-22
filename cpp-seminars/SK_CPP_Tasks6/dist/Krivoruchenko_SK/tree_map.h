#ifndef TREE_MAP_H
#define TREE_MAP_H

#include <cstddef>
#include <stdexcept>
#include <utility>

template <typename key_type, typename value_type, typename less_func>
class tree_map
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
      return m_tree == rhs.m_tree && m_node == rhs.m_node;
    }

    bool operator!= (const iterator &rhs) const { return !(*this == rhs); }

    bool operator< (const iterator &rhs) const
    {
      if (!m_node)
        return false;
      if (!rhs.m_node)
        return true;
      return less_func () (m_node->val.first, rhs.m_node->val.first);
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
      if (m_node->right)
        m_node = first (m_node->right);
      else
        {
          node *p = m_node->parent;
          while (p && m_node == p->right)
            {
              m_node = p;
              p = p->parent;
            }
          m_node = p;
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
      if (!m_node)
        m_node = last (m_tree->m_root);
      else if (m_node->left)
        m_node = last (m_node->left);
      else
        {
          node *p = m_node->parent;
          while (p && m_node == p->left)
            {
              m_node = p;
              p = p->parent;
            }
          m_node = p;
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
    friend class tree_map;

    const tree_map *m_tree = nullptr;
    node *m_node = nullptr;

    iterator (const tree_map *tree, node *p) : m_tree (tree), m_node (p) {}
  };

  tree_map () = default;
  ~tree_map () { clear (); }

  tree_map (tree_map &&rhs) noexcept { take (rhs); }

  tree_map & operator= (tree_map &&rhs) noexcept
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

  iterator begin () { return iterator (this, first (m_root)); }
  iterator end () { return iterator (this, nullptr); }

  const value_type & at (const key_type &it) const
  {
    const node *p = find_node (it);
    if (!p)
      throw std::out_of_range ("Key not found");
    return p->val.second;
  }

  value_type & at (const key_type &it)
  {
    node *p = find_node (it);
    if (!p)
      throw std::out_of_range ("Key not found");
    return p->val.second;
  }

  value_type & operator[] (const key_type &it)
  {
    node *parent = nullptr;
    node **place = locate (it, parent);
    if (!*place)
      {
        *place = new node (it, parent);
        ++m_size;
      }
    return (*place)->val.second;
  }

  bool insert (key_type &&it, value_type &&what)
  {
    node *parent = nullptr;
    node **place = locate (it, parent);
    if (*place)
      return false;
    *place = new node (std::move (it), std::move (what), parent);
    ++m_size;
    return true;
  }

  bool erase (const key_type &it)
  {
    node *parent = nullptr;
    node **place = locate (it, parent);
    node *p = *place;
    if (!p)
      return false;

    node *replacement;
    if (!p->left || !p->right)
      replacement = p->left ? p->left : p->right;
    else
      {
        replacement = first (p->right);
        if (replacement != p->right)
          {
            node *changed = replacement->parent;
            changed->left = replacement->right;
            if (changed->left)
              changed->left->parent = changed;
            replacement->right = p->right;
            p->right->parent = replacement;
          }
        replacement->left = p->left;
        p->left->parent = replacement;
      }
    *place = replacement;
    if (replacement)
      replacement->parent = parent;
    delete p;
    --m_size;
    return true;
  }

private:
  struct node
  {
    std::pair<key_type, value_type> val;
    node *left = nullptr, *right = nullptr, *parent;

    node (const key_type &key, node *p) : val (key, value_type ()), parent (p) {}

    node (key_type &&key, value_type &&value, node *p)
        : val (std::move (key), std::move (value)), parent (p) {}
  };

  node *m_root = nullptr;
  size_t m_size = 0;

  static node * first (node *p)
  {
    while (p && p->left)
      p = p->left;
    return p;
  }

  static node * last (node *p)
  {
    while (p && p->right)
      p = p->right;
    return p;
  }

  node ** locate (const key_type &key, node *&parent)
  {
    node **p = &m_root;
    while (*p && !((*p)->val.first == key))
      {
        parent = *p;
        p = less_func () (key, parent->val.first) ? &parent->left
                                                   : &parent->right;
      }
    return p;
  }

  node * find_node (const key_type &key) const
  {
    node *p = m_root;
    while (p && !(p->val.first == key))
      p = less_func () (key, p->val.first) ? p->left : p->right;
    return p;
  }

  void take (tree_map &rhs)
  {
    m_root = rhs.m_root;
    m_size = rhs.m_size;
    rhs.m_root = nullptr;
    rhs.m_size = 0;
  }

  void clear ()
  {
    node *p = m_root;
    while (p)
      {
        if (p->left)
          p = p->left;
        else if (p->right)
          p = p->right;
        else
          {
            node *parent = p->parent;
            if (parent && parent->left == p)
              parent->left = nullptr;
            else if (parent)
              parent->right = nullptr;
            delete p;
            p = parent;
          }
      }
    m_root = nullptr;
    m_size = 0;
  }
};

#endif
