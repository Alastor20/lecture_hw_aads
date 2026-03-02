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

template < class T > BiList< T > *addfake(BiList< T > *h)
{
  BiList< T > *r = static_cast< BiList< T > * >(::operator new(sizeof(BiList< T > *))); // T::T()
  r->next = h;
  r->prev = nullptr;
  return r;
}

template < class T > BiList< T > *rmfake(BiList< T > *h) noexcept
{
  BiList< T > *ret = h->next;
  ::operator delete(h);
  return ret;
}

template < class T > BiList< T > *add(BiList< T > *h, const T &d)
{
  BiList< T > mid = new BiList< T >{d, h, h->prev}; // T::T(cont T&)
  h->prev->next = mid;
  h->prev = mid;
  return mid;
}
template < class T > BiList< T > *insert(BiList< T > *h, const T &d)
{
  BiList< T > next = new BiList< T >{d, h->next, h}; // T::T(cont T&)
  h->next->prev = next;
  h->next = next;
  return next;
}
template < class T > BiList< T > *cut(BiList< T > *h) noexcept
{
  BiList< T > *ret = h->next;
  ret->prev = h->prev;
  h->prev->next = ret;
  delete h;
  return ret;
}
template < class T > BiList< T > *erase(BiList< T > *h) noexcept
{
  return h->next = cut(h->next);
}
template < class T > BiList< T > *clear(BiList< T > *h, BiList< T > *e) noexcept
{
  while (h != e) {
    h = cut(h);
  }
  return h;
}
template < class T, class F > F traverse(F f, BiList< T > *h, BiList< T > *e)
{
  for (; h != e; h = h->next) {
    f(h->val); // F::operator()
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
