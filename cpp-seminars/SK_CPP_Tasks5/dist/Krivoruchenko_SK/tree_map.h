#ifndef TREE_MAP_H
#define TREE_MAP_H

#include <cstddef>
#include <stdexcept>
#include <utility>

template <typename key_type, typename value_type, typename less_func>
class tree_map
{
public:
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
    node *parent = nullptr;
    node **place = locate (it, parent);
    if (!*place)
      {
        *place = new node {it, {}, nullptr, nullptr, parent, 1};
        ++m_size;
        update (parent);
      }
    return (*place)->val;
  }

  bool insert (key_type &&it, value_type &&what)
  {
    node *parent = nullptr;
    node **place = locate (it, parent);
    if (*place)
      return false;
    *place = new node {std::move (it), std::move (what), nullptr, nullptr,
                       parent, 1};
    ++m_size;
    update (parent);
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
    node *changed = parent;
    if (!p->left || !p->right)
      replacement = p->left ? p->left : p->right;
    else
      {
        replacement = p->right;
        while (replacement->left)
          replacement = replacement->left;
        if (replacement != p->right)
          {
            changed = replacement->parent;
            changed->left = replacement->right;
            if (changed->left)
              changed->left->parent = changed;
            replacement->right = p->right;
            p->right->parent = replacement;
          }
        else
          changed = replacement;
        replacement->left = p->left;
        p->left->parent = replacement;
      }
    *place = replacement;
    if (replacement)
      replacement->parent = parent;
    delete p;
    --m_size;
    update (changed);
    return true;
  }

  tree_map cut_subtree (const key_type &it)
  {
    tree_map result;
    node *parent = nullptr;
    node **place = locate (it, parent);
    if (*place)
      {
        result.m_root = *place;
        result.m_root->parent = nullptr;
        result.m_size = result.m_root->count;
        m_size -= result.m_size;
        *place = nullptr;
        update (parent);
      }
    return result;
  }

  size_t count_lt (const key_type &val) const
  {
    size_t count = 0;
    for (node *p = m_root; p;)
      {
        if (less_func () (p->key, val))
          {
            count += 1 + weight (p->left);
            p = p->right;
          }
        else
          p = p->left;
      }
    return count;
  }

private:
  struct node
  {
    key_type key;
    value_type val;
    node *left, *right, *parent;
    size_t count;
  };

  node *m_root = nullptr;
  size_t m_size = 0;

  static size_t weight (const node *p) { return p ? p->count : 0; }

  static void update (node *p)
  {
    for (; p; p = p->parent)
      p->count = 1 + weight (p->left) + weight (p->right);
  }

  node ** locate (const key_type &key, node *&parent)
  {
    node **p = &m_root;
    while (*p && !((*p)->key == key))
      {
        parent = *p;
        p = less_func () (key, parent->key) ? &parent->left : &parent->right;
      }
    return p;
  }

  node * find_node (const key_type &key) const
  {
    node *p = m_root;
    while (p && !(p->key == key))
      p = less_func () (key, p->key) ? p->left : p->right;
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
