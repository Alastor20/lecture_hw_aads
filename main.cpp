#include <cstddef>

template < class T > struct BiList
{
  T val;
  BiList< T > *next;
  BiList< T > *prev;
};

template < class T > BiList< T > *fake()
{
  constexpr size_t s = sizeof(BiList< T >);
  return static_cast< BiList< T > * >(::operator new(s));
}

template < class T > BiList< T > *addfake(BiList< T > *h)
{
  BiList< T > *r = static_cast< BiList< T > * >(::operator new(sizeof(BiList< T > *)));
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

template < class T > BiList< T > *add(BiList< T > *h, const T &d);
template < class T > BiList< T > *insert(BiList< T > *h, const T &d);
template < class T > BiList< T > *cut(BiList< T > *h) noexcept;
template < class T > BiList< T > *erase(BiList< T > *h) noexcept;
template < class T > BiList< T > *clear(BiList< T > *h, BiList< T > *e) noexcept;
template < class T, class F > F traverse(F f, BiList< T > *h, BiList< T > *e);

int main()
{}
