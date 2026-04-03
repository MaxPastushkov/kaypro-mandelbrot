#define FRAC 12
#define I2FIX(i) (i << FRAC)

short fixabs();
short fixmul();
short fixdiv();

struct Cx {
  short re;
  short im;
};

cadd();
cmul();
cabs();
short cmag2();
