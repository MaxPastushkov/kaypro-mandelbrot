/* Generate Mandelbrot Set
   Written by <others>, January 2026
   Retyped by Max Pastushkov, 2/4/2026 */
#include "complex.h"

main() {
  int x;
  int y;
  struct Cx z;
  struct Cx c;
  struct Cx next_z;
  short i;

  for (y=0; y<24; ++y) {
    for(x=0; x<80; ++x) {
      short fx;
      short fy;

      fx = (x - 61) * 36;
      fy = (12 - y) * 90;



      c.re = fx;
      c.im = fy;
      z = c;

      for (i=0; i<15; ++i) {
        /* Uncomment for sinking ship: */
        /* cabs(&z, &z); */
        cmul(&z, &z, &next_z);
        cadd(&next_z, &c, &next_z);

        if (cmag2(&next_z) > I2FIX(4)) {
          break;
        }

        z = next_z;
      }

      if (i == 15) {
        printf("#");
      } else {
        printf(".");
      }
    }
  }
}
