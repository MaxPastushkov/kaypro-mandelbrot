#include "complex.h"

short fixabs(a)
  short a;
{
  if (a >= 0) {
    return a;
  } else {
    return -a;
  }
}

short fixmul(a, b)
  short a;
  short b;
{
  return ((long) a * (long) b) >> FRAC;
}

short fixdiv(a, b)
  short a;
  short b;
{
  return (short) (((long) a << FRAC) / b);
}

cadd(a, b, c)
  struct Cx *a;
  struct Cx *b;
  struct Cx *c;
{
  c->re = a->re + b->re;
  c->im = a->im + b->im;
}

cmul(a, b, c)
  struct Cx *a;
  struct Cx *b;
  struct Cx *c;
{
  c->re = fixmul(a->re, b->re) - fixmul(a->im, b->im);
  c->im = fixmul(a->re, b->im) + fixmul(a->im, b->re);
}

cabs(a, r)
  struct Cx *a;
  struct Cx *r;
{
  r->re = fixabs(a->re);
  r->im = fixabs(a->im);
}

short cmag2(x)
  struct Cx *x;
{
  return fixmul(x->re, x->re) + fixmul(x->im, x->im);
}
