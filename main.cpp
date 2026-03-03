#include <cstddef>

// FAKE
// Неявный интерфейс для Т: T(), T(const T&)
// Неявный интерфейс для F: operator(), F(const F&)

template < class T > struct BiList
{
  T val;
  BiList< T > *next;
  BiList< T > *prev;
};

template < class T > BiList< T > *fake()
{
  constexpr size_t s = sizeof(BiList< T >);
  return static_cast< BiList< T > * >(::operator new(s)); // T::T()
}

template < class T > BiList< T > *addfake(BiList< T > *head)
{
  BiList< T > *r = static_cast< BiList< T > * >(::operator new(sizeof(BiList< T > *))); // T::T()
  r->next = head;
  r->prev = nullptr;
  return r;
}

template < class T > BiList< T > *rmfake(BiList< T > *head) noexcept
{
  BiList< T > *ret = head->next;
  ::operator delete(head);
  return ret;
}

template < class T > BiList< T > *add(BiList< T > *head, const T &d)
{
  BiList< T > mid = new BiList< T >{d, head, head->prev}; // T::T(cont T&)
  head->prev->next = mid;
  head->prev = mid;
  return mid;
}
template < class T > BiList< T > *insert(BiList< T > *head, const T &d)
{
  BiList< T > next = new BiList< T >{d, head->next, head}; // T::T(cont T&)
  head->next->prev = next;
  head->next = next;
  return next;
}
template < class T > BiList< T > *cut(BiList< T > *head) noexcept
{
  BiList< T > *ret = head->next;
  ret->prev = head->prev;
  head->prev->next = ret;
  delete head;
  return ret;
}
template < class T > BiList< T > *erase(BiList< T > *head) noexcept
{
  return head->next = cut(head->next);
}
template < class T > BiList< T > *clear(BiList< T > *h, BiList< T > *e) noexcept
{
  while (h != e) {
    h = cut(h);
  }
  return h;
}
template < class T, class F > F traverse(F f, BiList< T > *head, BiList< T > *end)
{
  for (; head != end; head = head->next) {
    f(head->val); // F::operator()
  }
  return f; // F::F(const F&)
}

template < class T, class F > F rTraverse(F f, BiList< T > *tail, BiList< T > *end)
{
  for (; tail != end; tail = tail->prev) {
    f(tail->val); // F::operator()
  }
  return f; // F::F(const F&)
}

template < class T > BiList< T > convert(T *arr, size_t size)
{
  BiList< T > *head = fake< T >();
  BiList< T > list = head;
  for (size_t i = 0; i < size; ++i) {
    try {
      list = insert(list, arr[i]); // T::T(cont T&)
    } catch (...) {
      clear(head, nullptr);
      throw;
    }
  }
  return head;
}
