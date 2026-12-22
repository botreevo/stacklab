// NES dealing against its exact odds: a repeat 1 in 28, any other piece 9 in 56. With NES=2, against the console's table.
#include "../src/board.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
  ENDLESS(rng, 1); static long n[7][7]; long most = 70000000, seen[7] = {0}; int last = endlessPiece(&rng);
  for (long i = 0; i < most; i++) { int p = endlessPiece(&rng); n[last][p]++; seen[last]++; last = p; }
  double worst = 0, share[7];
  static const int order[7] = {6, 2, 5, 1, 4, 3, 0}, number[7] = {0x12, 0x0a, 0x07, 0x0e, 0x0b, 0x08, 0x02};
  for (int a = 0; a < 7; a++) {
    double second[7];
    for (int b = 0; b < 7; b++) second[b] = NES == 2 ? .125 : 1 / 7.;
    if (NES == 2) second[order[number[a] % 7]] += .125;
    for (int b = 0; b < 7; b++) {
      double p = (a != b) / 8. + second[b] / 4, z = (n[a][b] - seen[a] * p) / sqrt(seen[a] * p * (1 - p));
      if (fabs(z) > worst) worst = fabs(z);
    }
    share[a] = 100. * seen[a] / most;
  }
  printf("NES=%d: largest of 49 gaps %.2f standard errors; share of pieces IOJLSZT", NES, worst);
  for (int a = 0; a < 7; a++) printf(" %.2f", share[a]);
  puts(""); assert(worst < 4.5);
}
