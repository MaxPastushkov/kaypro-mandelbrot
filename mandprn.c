/* Generate Mandelbrot Set
   Output to an Apple Imagewriter II Dot Matrix Printer
   Written by <others>, January 2026
   Retyped by Max Pastushkov, 2/4/2026 */
#include "stdio.h"
#include "complex.h"

#define SIZE_X 384
#define SIZE_Y 512
#define ITERATIONS 15

main() {
  int x;
  int chary;
  int y;
  struct Cx c;
  struct Cx z;
  struct Cx next_z;
  short i;
  FILE *fp;

/*  out(0x0, 0xE); /* Set baud to 9600 */
  if ((fp = fopen("out.bin", "w")) == NULL) {
    printf("Could not open serial!\n");
    return -1;
  }
  setbuf(fp, NULL); /* Disable buffering */
  printf("Writing to printer.\n");
  fprintf(fp, "\x1Bn\x1BT16"); /* Set square characters */

  for (chary=0; chary<SIZE_Y/8; ++chary) {
    fprintf(fp, "\x1Bg%03d", SIZE_X/8); /* Send line width */
    for (x=0; x<SIZE_X; ++x) {
      short fx;
      short fy;
      unsigned char col = 0;

      for (y=0; y<8; y++) {
        fy = (10008 / SIZE_X * x) - 5000;
        fx = (13344/ SIZE_Y * (chary*8+y)) - 8500;


        c.re = fx;
        c.im = fy;
        z = c;

        for (i=0; i<ITERATIONS; ++i) {
          /* Uncomment for sinking ship: */
          /* cabs(&z, &z); */
          cmul(&z, &z, &next_z);
          cadd(&next_z, &c, &next_z);

          if (cmag2(&next_z) > I2FIX(4)) {
              break;
          }

          z = next_z;
        }

        if (i == ITERATIONS) {
          col |= (1 << y);
        } else {
          col &= ~(1 << y);
        }
      }
      fputc(col, fp);
      printf("(%d, %d): %d\n", x, chary, col);
    }
    printf("Finished line\n");
    fprintf(fp, "\n");
  }

  fclose(fp);
}
